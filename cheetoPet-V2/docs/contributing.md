# Contributing

## Change discipline

- Make the smallest change that satisfies the task.
- Preserve existing dirty and untracked work.
- Do not reformat unrelated code or regenerate unrelated assets.
- For behavior changes, add focused tests or observable smoke validation when
  the project has an appropriate harness.

## C++ conventions

- Match nearby naming and namespace style.
- Include direct dependencies rather than relying on transitive headers.
- Keep interfaces and concrete implementations distinguishable.
- Be conservative with fixed-width integer, layout, timing, and hardware-facing
  assumptions.
- Validate initialization and failure behavior consistently with the subsystem.

## Generated code

Only regenerate assets explicitly in scope. Review dimensions, palette,
transparency, include/use sites, and whether the generated header should be
committed.

## Validation

For software changes, run at least:

```sh
./build.sh --check
```

If the PC runtime is relevant and display/audio availability permits, also run
`./build.sh` and verify the changed flow. Report environment limitations rather
than claiming a runtime check passed.

