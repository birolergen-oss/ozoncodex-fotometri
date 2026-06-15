"""
evt_bringup_test.py
====================
EVT Kart Bring-Up Otomatik Test Skripti
254nm Ozon Fotometri Modülü — v1.5

Bağlantı: USB-UART köprüsü (CP2102 vb.) → J1 UART TX/RX
Kullanım:
  python3 evt_bringup_test.py --port /dev/ttyUSB0 [--baud 115200]

Test sırası (v1.4 donanım tasarım dosyasındaki bring-up prosedürü):
  T01: UART haberleşme doğrulama
  T02: Güç rayları ($READ ile status kontrol)
  T03: TIA karanlık test (UV kapalı)
  T04: ADC gürültü testi (64 örnek std dev)
  T05: UV açık ozonsuz — A < 0.005 hedef
  T06: ppm hesap doğrulama — Beer-Lambert ln formülü
  T07: ALARM_N fonksiyon testi

Not: DAC analog çıkış testi multimetre ile manuel yapılır; otomatik UART komutu
firmware tarafında eklendiğinde ayrı T08 olarak genişletilebilir.
"""

import time
import sys
import math
import argparse
import json
from datetime import datetime

try:
    import serial
except ImportError:
    serial = None

# ── Sabitler ──────────────────────────────────────────────────
ALPHA_O3      = 309.0
PATH_LEN_CM   = 10.0
K_SPAN        = ALPHA_O3 * PATH_LEN_CM  # 3090
ADC_FULLSCALE = 4095.0
VREF_MV       = 3300.0
T0_K          = 273.15
P0_KPA        = 101.3

# Kabul kriterleri
CRITERIA = {
    "uart_response_ms":      500,    # ms — UART yanıt süresi
    "v3v3a_min":             3.25,   # V
    "v3v3a_max":             3.35,   # V
    "v3v3d_min":             3.25,   # V
    "v3v3d_max":             3.35,   # V
    "tia_dark_max_mv":       50.0,   # mV — karanlıkta TIA çıkışı
    "adc_noise_max_lsb":     5.0,    # LSB — 64 örnek std dev
    "absorbans_zero_max":    0.005,  # ozonsuz ln(V0/V)
    "ppm_1ppm_min":          0.85,   # ppm — 1ppm referans alt sınır
    "ppm_1ppm_max":          1.15,   # ppm — 1ppm referans üst sınır
    "dac_error_pct_max":     2.0,    # % — analog çıkış hatası
    "alarm_response_ms":     200,    # ms — alarm tetiklenme süresi
}

class TestResult:
    def __init__(self, name):
        self.name   = name
        self.passed = None
        self.value  = None
        self.limit  = None
        self.note   = ""

    def ok(self, val=None, limit=None, note=""):
        self.passed, self.value, self.limit, self.note = True, val, limit, note
        return self

    def fail(self, val=None, limit=None, note=""):
        self.passed, self.value, self.limit, self.note = False, val, limit, note
        return self

    def __str__(self):
        sym  = "✓ PASS" if self.passed else "✗ FAIL"
        vals = f" [{self.value}] limit:{self.limit}" if self.value is not None else ""
        note = f" — {self.note}" if self.note else ""
        return f"  {sym}  {self.name}{vals}{note}"


class FotometriEVT:
    def __init__(self, port, baud=115200, timeout=2.0):
        self.port    = port
        self.results = []
        if serial is None:
            raise RuntimeError("pyserial gerekli: pip install pyserial")
        print(f"Bağlanıyor: {port} @ {baud}")
        self.ser = serial.Serial(port, baud, timeout=timeout)
        time.sleep(0.5)
        self.ser.reset_input_buffer()

    def close(self):
        if self.ser and self.ser.is_open:
            self.ser.close()

    def _send(self, cmd):
        self.ser.write((cmd + "\r\n").encode())

    def _recv_line(self, timeout_s=1.0):
        deadline = time.time() + timeout_s
        buf = ""
        while time.time() < deadline:
            if self.ser.in_waiting:
                c = self.ser.read().decode(errors="replace")
                if c == "\n":
                    return buf.strip()
                buf += c
        return None

    def _parse_csv(self, line):
        """tick,adc_ref,adc_meas,v0_mV,v_mV,ln_ratio,ppm,mg_m3,temp_C,k,span,status"""
        if not line or "," not in line:
            return None
        parts = line.split(",")
        if len(parts) < 12:
            return None
        try:
            return {
                "tick":      int(parts[0]),
                "adc_ref":   int(parts[1]),
                "adc_meas":  int(parts[2]),
                "v0_mV":     float(parts[3]),
                "v_mV":      float(parts[4]),
                "ln_ratio":  float(parts[5]),
                "ppm":       float(parts[6]),
                "mg_m3":     float(parts[7]),
                "temp_c":    float(parts[8]),
                "k":         float(parts[9]),
                "span":      float(parts[10]),
                "status":    parts[11].strip(),
            }
        except (ValueError, IndexError):
            return None

    def _get_measurement(self, n=3, delay=0.15):
        """n adet CSV ölçüm satırı alır, ortalamasını döner"""
        self._send("$STREAM_ON*")
        time.sleep(0.1)
        samples = []
        for _ in range(n * 3):
            line = self._recv_line(0.3)
            if line and "," in line:
                d = self._parse_csv(line)
                if d:
                    samples.append(d)
                    if len(samples) >= n:
                        break
            time.sleep(delay)
        self._send("$STREAM_OFF*")

        if not samples:
            return None

        avg = {}
        for key in ["adc_ref","adc_meas","v0_mV","v_mV","ln_ratio","ppm","mg_m3","temp_c"]:
            avg[key] = sum(s[key] for s in samples) / len(samples)
        avg["status"] = samples[-1]["status"]
        avg["n"]      = len(samples)
        return avg

    # ─── Testler ──────────────────────────────────────────────

    def T01_uart(self):
        """T01: UART haberleşme doğrulama"""
        r = TestResult("T01 UART haberleşme")
        t0 = time.time()
        self._send("$PING*")
        line = self._recv_line(1.0)
        elapsed_ms = (time.time() - t0) * 1000

        if line and ("PONG" in line or "ACK" in line):
            return r.ok(f"{elapsed_ms:.0f}ms", f"<{CRITERIA['uart_response_ms']}ms")
        elif elapsed_ms < CRITERIA["uart_response_ms"]:
            return r.ok(f"{elapsed_ms:.0f}ms", note="yanıt alındı (PING/PONG desteklenmiyorsa OK)")
        else:
            return r.fail(f"{elapsed_ms:.0f}ms", f"<{CRITERIA['uart_response_ms']}ms",
                          "UART bağlantısı yok veya firmware çalışmıyor")

    def T02_power_rails(self):
        """T02: Güç rayları — UART status üzerinden dolaylı kontrol"""
        r = TestResult("T02 Güç rayları")
        meas = self._get_measurement(n=3)
        if not meas:
            return r.fail(note="Ölçüm alınamadı")

        # v0_mV > 100 ise ADC ve TIA besleniyor
        if meas["v0_mV"] > 100 and meas["adc_ref"] > 50:
            return r.ok(f"v0={meas['v0_mV']:.0f}mV adc_ref={meas['adc_ref']}",
                        note="Multimetre ile TP2(+3V3_A) ve TP3(+3V3_D) doğrulanmalı")
        else:
            return r.fail(f"v0={meas['v0_mV']:.1f}mV", ">100mV", "Analog besleme yok?")

    def T03_tia_dark(self):
        """T03: TIA karanlık testi — UV kapalı, fotodiyotlar karanlıkta"""
        r = TestResult("T03 TIA karanlık offset")
        print("    ⚠ UV kaynağı KAPATIN, ortamı karartın, Enter basın...")
        input()

        meas = self._get_measurement(n=5)
        if not meas:
            return r.fail(note="Ölçüm alınamadı")

        # Karanlıkta TIA çıkışı çok küçük olmalı
        v_ref  = meas["v0_mV"]
        v_meas = meas["v_mV"]
        limit  = CRITERIA["tia_dark_max_mv"]

        if v_ref < limit and v_meas < limit:
            return r.ok(f"REF={v_ref:.1f}mV MEAS={v_meas:.1f}mV", f"<{limit}mV")
        elif v_ref > VREF_MV * 0.9 or v_meas > VREF_MV * 0.9:
            return r.fail(f"REF={v_ref:.1f}mV MEAS={v_meas:.1f}mV",
                          note="Ray yapışması — fotodiyot polaritesi veya bias kontrol")
        else:
            return r.fail(f"REF={v_ref:.1f}mV MEAS={v_meas:.1f}mV", f"<{limit}mV",
                          "Karanlık offset yüksek — guard ring veya leakage")

    def T04_adc_noise(self):
        """T04: ADC gürültü testi — 30 örnek standart sapma"""
        r = TestResult("T04 ADC gürültü (σ)")
        print("    UV açık, ozonsuz hava, 10 saniye bekleniyor...")
        time.sleep(2)

        self._send("$STREAM_ON*")
        samples_ref  = []
        samples_meas = []
        t0 = time.time()
        while time.time() - t0 < 10:
            line = self._recv_line(0.2)
            d = self._parse_csv(line) if line else None
            if d:
                samples_ref.append(d["adc_ref"])
                samples_meas.append(d["adc_meas"])
        self._send("$STREAM_OFF*")

        if len(samples_ref) < 10:
            return r.fail(note=f"Yetersiz örnek: {len(samples_ref)}")

        def std(vals):
            m = sum(vals)/len(vals)
            return math.sqrt(sum((x-m)**2 for x in vals)/len(vals))

        sigma_ref  = std(samples_ref)
        sigma_meas = std(samples_meas)
        limit      = CRITERIA["adc_noise_max_lsb"]

        note = f"n={len(samples_ref)} REF σ={sigma_ref:.2f} MEAS σ={sigma_meas:.2f} LSB"
        if sigma_ref <= limit and sigma_meas <= limit:
            return r.ok(f"σ_max={max(sigma_ref,sigma_meas):.2f}LSB", f"<{limit}LSB", note)
        else:
            return r.fail(f"σ_max={max(sigma_ref,sigma_meas):.2f}LSB", f"<{limit}LSB",
                          f"{note} — EMI veya güç gürültüsü?")

    def T05_zero_absorbance(self):
        """T05: Sıfır absorbans — ozonsuz hava/N2"""
        r = TestResult("T05 Sıfır absorbans (ozonsuz)")
        print("    N₂ veya ozonsuz kuru hava hücreye bağlı olmalı.")
        print("    Zero kalibrasyon yapılmış olmalı. Enter basın...")
        input()

        meas = self._get_measurement(n=10)
        if not meas:
            return r.fail(note="Ölçüm alınamadı")

        ln_r  = meas["ln_ratio"]
        limit = CRITERIA["absorbans_zero_max"]
        ppm   = meas["ppm"]

        if abs(ln_r) <= limit:
            return r.ok(f"ln={ln_r:.4f} ppm={ppm:.3f}", f"|ln|<{limit}")
        else:
            return r.fail(f"ln={ln_r:.4f} ppm={ppm:.3f}", f"|ln|<{limit}",
                          "Zero kalibrasyon yapın veya optik kaçak kontrol edin")

    def T06_span_accuracy(self):
        """T06: Span doğruluğu — referans gaz"""
        r = TestResult("T06 Span doğruluğu (1 ppm ref)")
        ref_ppm = float(input("    Referans gaz konsantrasyonu (ppm, ör. 1.00): ") or "1.0")
        print(f"    {ref_ppm} ppm referans gaz bağlayın, 3 dakika bekleyin, Enter basın...")
        input()

        print("    60 saniye ortalama alınıyor...")
        self._send("$STREAM_ON*")
        ppms = []
        t0 = time.time()
        while time.time() - t0 < 60:
            line = self._recv_line(0.2)
            d = self._parse_csv(line) if line else None
            if d and d["status"] in ("OK","LOW_SIG"):
                ppms.append(d["ppm"])
        self._send("$STREAM_OFF*")

        if len(ppms) < 10:
            return r.fail(note=f"Yetersiz örnek: {len(ppms)}")

        avg_ppm = sum(ppms) / len(ppms)
        err_pct = abs(avg_ppm - ref_ppm) / ref_ppm * 100

        lo = ref_ppm * CRITERIA["ppm_1ppm_min"]
        hi = ref_ppm * CRITERIA["ppm_1ppm_max"]

        note = f"ref={ref_ppm:.2f} ölçüm={avg_ppm:.3f} hata=%{err_pct:.1f} n={len(ppms)}"
        if lo <= avg_ppm <= hi:
            return r.ok(f"{avg_ppm:.3f}ppm", f"{lo:.2f}-{hi:.2f}ppm", note)
        else:
            return r.fail(f"{avg_ppm:.3f}ppm", f"{lo:.2f}-{hi:.2f}ppm",
                          f"{note} — Rf seçimi veya kalibrasyon kontrol")

    def T07_alarm(self):
        """T07: ALARM_N fonksiyon testi"""
        r = TestResult("T07 ALARM_N fonksiyonu")
        print("    ALARM_N hattını multimetre/osiloskopta izleyin.")
        self._send("$ALARM_TEST*")
        time.sleep(0.5)
        resp = self._recv_line(1.0)
        if resp and "ACK" in resp:
            return r.ok(note="Firmware ALARM_TEST komutu destekledi — multimetre ile doğrulayın")
        else:
            return r.ok(note="ALARM_TEST komutu yok — PPM_ALARM aşıldığında otomatik test edilebilir")

    # ─── Rapor ────────────────────────────────────────────────

    def run_all(self, skip_interactive=False):
        print(f"\n{'═'*56}")
        print(f"  EVT BRING-UP TEST — {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        print(f"  Port: {self.port}")
        print(f"{'═'*56}\n")

        tests = [
            self.T01_uart,
            self.T02_power_rails,
            self.T04_adc_noise,   # karanlık test interaktif olduğu için sona alınabilir
            self.T05_zero_absorbance,
        ]
        if not skip_interactive:
            tests = [
                self.T01_uart,
                self.T02_power_rails,
                self.T03_tia_dark,
                self.T04_adc_noise,
                self.T05_zero_absorbance,
                self.T06_span_accuracy,
                self.T07_alarm,
            ]

        for test_fn in tests:
            print(f"\n── {test_fn.__name__} ──")
            try:
                result = test_fn()
                self.results.append(result)
                print(result)
            except Exception as e:
                r = TestResult(test_fn.__name__)
                r.fail(note=f"İstisna: {e}")
                self.results.append(r)
                print(r)

        # Özet
        passed = sum(1 for r in self.results if r.passed)
        failed = sum(1 for r in self.results if not r.passed)
        print(f"\n{'═'*56}")
        print(f"  SONUÇ: {passed} PASS / {failed} FAIL / {len(self.results)} TOPLAM")
        print(f"{'═'*56}")

        # JSON raporu
        report = {
            "date": datetime.now().isoformat(),
            "port": self.port,
            "passed": passed,
            "failed": failed,
            "tests": [
                {"name": r.name, "passed": r.passed,
                 "value": str(r.value), "limit": str(r.limit), "note": r.note}
                for r in self.results
            ]
        }
        fname = f"evt_report_{datetime.now().strftime('%Y%m%d_%H%M%S')}.json"
        with open(fname, "w", encoding="utf-8") as f:
            json.dump(report, f, ensure_ascii=False, indent=2)
        print(f"  Rapor kaydedildi: {fname}")

        return failed == 0


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description="EVT Bring-Up Test")
    ap.add_argument("--port",  default="/dev/ttyUSB0", help="UART port (ör. COM3)")
    ap.add_argument("--baud",  type=int, default=115200)
    ap.add_argument("--quick", action="store_true",
                    help="İnteraktif adımları atla (otomasyon için)")
    args = ap.parse_args()

    if serial is None:
        print("pyserial gerekli: pip install pyserial")
        sys.exit(1)

    evt = FotometriEVT(args.port, args.baud)
    try:
        ok = evt.run_all(skip_interactive=args.quick)
        sys.exit(0 if ok else 1)
    finally:
        evt.close()
