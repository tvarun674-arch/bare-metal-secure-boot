static const u32 firmware[] __attribute__((aligned(4)))={
#ifdef TAMPER
0x02b00513,
#else
0x02a00513,
#endif
0x00008067};
static const u64 expected_tag=0xeebdff3348920e6dULL;
