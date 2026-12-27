import Std

theorem bidBelowAsk (ask : Nat) (h : 2 ≤ ask) : max 1 (ask*9/10) < ask := by omega
theorem buyCash (cash amount unitCost : Nat) (h : amount * unitCost ≤ cash) :
    cash - amount * unitCost + amount * unitCost = cash := Nat.sub_add_cancel h
theorem stockTransfer (store hold qty : Nat) (h : qty ≤ store) :
    store - qty + (hold + qty) = store + hold := by omega
