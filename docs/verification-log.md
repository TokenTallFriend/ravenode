# Verification log

Facts the code relies on, checked against the pinned Zephyr version and the
relevant standards or manuals before use. Newest entries at the bottom.

| Date | Item | Checked against | Result |
| --- | --- | --- | --- |
| 2026-12-04 | West module names for STM32H7 builds | `zephyr/west.yml` at v4.5.0 | `cmsis_6` and `hal_stm32` are correct (a separate legacy `cmsis` also exists; not needed). Confirmed by a clean `nucleo_h743zi` build. |
| 2026-12-04 | Board name for the Nucleo-H743ZI2 (part of 11.2 #1) | `zephyr/boards/st/` at v4.5.0 | `nucleo_h743zi` exists (also `nucleo_h753zi`); full target resolves to `nucleo_h743zi/stm32h743xx`. Ethernet/PTP enablement not yet checked. |
| 2026-12-04 | Generated app version header | `zephyr/CMakeLists.txt` at v4.5.0 | A `VERSION` file next to the app generates `<zephyr/app_version.h>` (not `<app_version.h>`). |
