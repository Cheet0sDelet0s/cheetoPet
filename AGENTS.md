# Repository agent instructions

## Scope

This repository contains the virtual-pet project and hardware work. The software
application is under `cheetoPet-V2/`; PCB files are under `pcb/`.

## Working rules

- Work from `cheetoPet-V2/` for software tasks unless the task concerns
  repository-level documentation or `pcb/`.
- Do not reset, clean, or revert existing changes. Preserve dirty and untracked
  files, and do not modify generated assets or generated headers unless the task
  requires it.
- Prefer small, targeted changes. Do not silently rename or reformat large
  subsystems.
- Read the nearest project instructions before editing. For software work, also
  follow `cheetoPet-V2/AGENTS.md`.

## Hardware boundary

Treat `pcb/` and firmware changes as separate concerns unless explicitly asked
to change both. Firmware ESP32 support is incomplete; do not assume its
placeholder drivers are buildable.

