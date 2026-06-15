# STM32CubeIDE Tam Proje Agaci v1.7

Beklenen nihai proje yapisi:

```text
Fotometri_FW/
  .project
  .cproject
  fotometri_254nm.ioc
  Core/
    Inc/
      main.h
      fotometri.h
      fw_version.h
      calibration_store.h
    Src/
      main.c
      fotometri.c
      freertos_tasks.c
      calibration_store.c
      uart_protocol.c
  Drivers/
    STM32G4xx_HAL_Driver/
    CMSIS/
  Middlewares/
    Third_Party/FreeRTOS/
  STM32G431CBUX_FLASH.ld
  Release/
    fotometri_fw_vX_Y_Z.bin
    fotometri_fw_vX_Y_Z.hex
    fotometri_fw_vX_Y_Z.elf
    build_log.txt
```

## Nihai release sarti
- Clean build alinmis olmali.
- Warning listesi incelenmis olmali.
- `.bin`, `.hex`, `.elf` ve `build_log.txt` release klasorune konmali.
- Versiyon header ile dosya adi ayni revizyonu gostermeli.
