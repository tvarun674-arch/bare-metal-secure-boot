# bare-metal-secure-boot

## Native RV64 boot
Assembly initializes stack and BSS; C validates a SipHash-2-4 known-answer vector and authenticates an eight-byte executable payload before calling it. QEMU virt UART at 0x10000000 reports acceptance or rejection. On Ubuntu 24.04 install gcc-riscv64-unknown-elf and qemu-system-misc and follow .github/workflows/boot.yml. Valid firmware returns 42; -DTAMPER changes the instruction without updating its tag and must be rejected. CI uploads UART logs. The public embedded key and 64-bit MAC are educational only: no protected OTP, immutable ROM, anti-rollback or physical hardware. Python HMAC model is independent of native SipHash.
