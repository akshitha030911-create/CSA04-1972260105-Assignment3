M = 100.0
F = 8_000_000.0
for p in (1/1_000, 1/100_000, 1/1_000_000):
    print(f"fault probability={p:.8g}: EAT={(1-p)*M+p*F:,.2f} ns")
limit = 1.10 * M
pmax = (limit-M)/(F-M)
print(f"maximum fault probability for 10% slowdown: {pmax:.10g} (about 1 in {1/pmax:,.0f})")
