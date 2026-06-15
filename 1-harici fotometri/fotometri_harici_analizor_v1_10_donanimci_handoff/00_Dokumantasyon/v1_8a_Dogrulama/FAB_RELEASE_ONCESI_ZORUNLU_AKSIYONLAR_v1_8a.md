# Fab Release Oncesi Zorunlu Aksiyonlar - v1.8a

Bu paket PCB uretimine dogrudan gonderilmemelidir. Asagidaki maddeler kapanmadan fab release verilmemelidir.

1. KiCad'de `fotometri_254nm_v1_8_complete.kicad_pcb` acilacak.
2. Tum footprintler sematik ile guncellenecek.
3. Tum netler route edilecek.
4. Gerekiyorsa zone/fill alanlari eklenecek.
5. Montaj delikleri, connector delikleri, test noktasi padleri dogrulanacak.
6. ERC/DRC calistirilacak ve 0 kritik hata elde edilecek.
7. Gerber/drill/pick-place yeniden export edilecek.
8. Gerber viewer ile katmanlar gozle kontrol edilecek.
9. BOM, PnP ve PCB ref listeleri eslestirilecek.
10. PCB release sign-off imzalanacak.

Durum etiketi: EVT_PARTIAL_OK__FAB_RELEASE_BLOCKED
