LABS := \
	labs/00_toolchain \
	labs/01_c_to_asm \
	labs/02_object_files \
	labs/03_linking_libc \
	labs/04_no_libc_start \
	labs/05_raw_syscalls \
	labs/06_tiny_libc \
	labs/07_fake_kernel_syscall_dispatcher \
	labs/08_cpu_trap_simulator \
	labs/09_minimal_qemu_kernel \
	labs/10_challenges

DEMO_LABS := \
	labs/00_toolchain \
	labs/01_c_to_asm \
	labs/02_object_files \
	labs/03_linking_libc

STARTER_CHECK_LABS := \
	labs/00_toolchain \
	labs/01_c_to_asm \
	labs/02_object_files \
	labs/03_linking_libc \
	labs/09_minimal_qemu_kernel \
	labs/10_challenges

.PHONY: help build demo check check-starter clean inspect

help:
	@printf '%s\n' 'Targets:'
	@printf '  %-12s %s\n' build 'compile all starter artifacts'
	@printf '  %-12s %s\n' demo 'run only completed starter demos'
	@printf '  %-12s %s\n' check-starter 'run only checks expected to pass before TODOs'
	@printf '  %-12s %s\n' check 'run lab checks; later labs fail until TODOs are done'
	@printf '  %-12s %s\n' clean 'remove build outputs'

build:
	@set -e; for lab in $(LABS); do \
		printf '\n== build %s ==\n' "$$lab"; \
		$(MAKE) -C "$$lab" build; \
	done

demo:
	@set -e; for lab in $(DEMO_LABS); do \
		printf '\n== demo %s ==\n' "$$lab"; \
		$(MAKE) -C "$$lab" run; \
	done

check:
	@status=0; for lab in $(LABS); do \
		printf '\n== check %s ==\n' "$$lab"; \
		if $(MAKE) -C "$$lab" check; then \
			printf 'PASS %s\n' "$$lab"; \
		else \
			printf 'TODO or failure in %s\n' "$$lab"; \
			status=1; \
		fi; \
	done; \
	exit $$status

check-starter:
	@set -e; for lab in $(STARTER_CHECK_LABS); do \
		printf '\n== starter check %s ==\n' "$$lab"; \
		$(MAKE) -C "$$lab" check; \
	done

inspect:
	@printf '%s\n' 'Usage: ./scripts/inspect.sh path/to/elf-or-object'

clean:
	@set -e; for lab in $(LABS); do \
		$(MAKE) -C "$$lab" clean; \
	done
	@rm -rf labs/sandbox/*.txt
