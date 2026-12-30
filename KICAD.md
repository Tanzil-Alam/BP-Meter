# BP-Meter — KiCad schematic spec

Format per Sir via TANZIO: KiCad source + PDF/PNG export. Prepare-only. Heart-rate estimator only, not blood pressure/medical — put that note on sheet.

## Tooling status (checked 2026-12-29)

KiCad is **not installed** in Kanzio's VM (`kicad`, `kicad-cli`, `eeschema` not found), so no `.kicad_sch` was produced — a hand-written file could not be opened/verified/exported here and would risk being a faked native format. Remaining step: create the KiCad project from the exact spec below on a machine with KiCad, run ERC, then export PDF/PNG from KiCad and replace the interim exports.

Interim readable exports genuinely produced here from `schematic.svg` via LibreOffice: `schematic.pdf`, `schematic.png` (plus the SVG itself). These are **not** KiCad exports.

## KiCad recreation instructions (general)

1. New KiCad project named as the repo; single-sheet schematic, A4 landscape, title block: project name, date, "Prepare-only — not for fabrication".
2. Use generic/module symbols (no PCB footprints assigned unless Sir confirms a PCB): a rectangular module symbol per board/module below with exactly the named pins, `Device:R`/`Device:LED`/`Switch:SW_Push`/`power:GND`/`power:+3V3`/`power:+5V` where listed.
3. Wire exactly the net table below; add net labels as named; common GND net everywhere stated; power flags (PWR_FLAG) on supply nets to satisfy ERC.
4. Add text notes for every "TBC/unconfirmed" item — do not wire invented connections for them; leave those pins unconnected with no-connect markers and a note.
5. Run ERC, resolve/annotate every warning, export PDF (File > Plot) + PNG, verify exports open and match this spec pin-for-pin before any upload (Sir's explicit yes required for GitHub).

## Symbols / pins

- U1 ESP8266 dev board (exact model TBC — module symbol, note): A0, SUPPLY_PIN_TBC, GND, USB
- U2 Analog pulse sensor (exact model TBC — module symbol, note): SIGNAL, VCC, GND
- J1 USB power/programming (connector depends on board — note only)

## Net table (verified: heart_monitor.ino analogRead(A0); README/BOM.csv)

| Net | Connect |
|---|---|
| PULSE_SIGNAL | U2.SIGNAL — U1.A0 |
| SENSOR_SUPPLY_TBC | U2.VCC — U1.SUPPLY_PIN_TBC — **do not assign a voltage**; note: Sir confirm sensor supply + output voltage and board A0 limit before wiring |
| GND | U2.GND — U1.GND |
| USB | J1 — U1.USB (note only) |

Notes: board NodeMCU (Sir confirmed, exact variant TBC); sensor unconfirmed — Sir not sure; breadboard optional; no case used.
