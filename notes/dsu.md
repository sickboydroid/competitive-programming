# DSU

- Merging a lower rank set into higher rank GENERALLY gives more compressed tress.
  - For ranking we use depth or size. Note that merging with ranking is a heuristic i.e it doesn't improve worst case tc but improves practical performance
  - The depth is upper bound of height of tree because after path compression, it might change.
- Amortized tc of union by rank is $O(1)$ (actually $O(\alpha(1)$) but inverse ackermen function grows very slowly, doesn't exceed 4 for $n < 10^{600})$). Amortized complexity is the total time per operation, evaluated over a sequence of multiple operations. The idea is to guarantee the total time of the entire sequence, while allowing single operations to be much slower then the amortized time. E.g. in our case a single call might take  $O(\log n)$  in the worst case, but if we do  $m$  such calls back to back we will end up with an average time of  $O(\alpha(n))$ .

---
