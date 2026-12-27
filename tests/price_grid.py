"""Enumerate the complete parameter box submitted to the local research service."""
cases = 0
for base in range(5,121):
    for need in range(8,61):
        for adj in (-10,0,10):
            previous = 10**9
            for stock in range(241):
                rate = min(180, max(50,150 - stock * 50 // need + adj))
                ask = max(2, (base * rate + 50) // 100)
                bid = max(1,ask * 9 // 10)
                assert 1 <= bid < ask <= previous
                previous = ask
                cases += 1
print("PASS monotonic ask and negative same-tick round trip per unit",cases)
