# Lab 07: Fake Kernel Syscall Dispatcher in User Space

Goal: simulate what the kernel sees after a syscall: machine state, not a C function call.

You will edit `fake_kernel.c` and `fake_user_program.c`.

## Commands

```sh
make build
make run
make objdump
make check
```

## Tasks

- Fill in `fake_syscall_dispatch(struct cpu_state *)`.
- Switch on `cpu->rax`.
- Implement fake cases for:
  - `SYS_FAKE_WRITE`
  - `SYS_FAKE_EXIT`
  - `SYS_FAKE_GETPID`
- Fill in the fake user-side ABI setup so arguments land in `rdi`, `rsi`, and `rdx`.

## Expected Observations

- The fake kernel receives register state.
- The syscall number is just data in `rax`.
- The meaning of `rdi`, `rsi`, and `rdx` depends on the ABI agreement.

## Questions Before Moving On

Answer in `../../notes/questions.md`.

- What did the fake kernel receive?
- Where did the fake user program place the syscall number?
- Why is this different from a normal C function call?

