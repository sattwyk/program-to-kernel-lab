# Lab 08: CPU Trap and Interrupt Simulator

Goal: model the mechanism behind a controlled privilege transition.

You will edit `cpu_sim.c`.

## Commands

```sh
make build
make run
make check
```

## Tasks

- Add mode checks for privileged instructions.
- Dispatch syscall, page-fault, and timer traps to their configured entry addresses.
- Model return-to-user after a kernel handler.
- Keep the simulator small. This is a model, not a real emulator.

## Expected Observations

- User code does not freely enter kernel mode.
- `syscall` is a controlled transition.
- Illegal privileged instructions in user mode trap.
- Timer interrupts can transfer control without the user program asking.
- The CPU provides mechanism; the kernel defines policy.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What caused the mode to change?
- What state did the simulated CPU save or reinterpret?
- Which part of the model represented CPU behavior and which part represented kernel behavior?

