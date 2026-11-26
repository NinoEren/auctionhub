# REFLECTION

## 1. Algorithm–Scenario Justification

### A. Insertion Sort — Live Auction Monitor

In a live auction, new bids keep arriving and are inserted into a list that is already almost in order. Insertion sort runs in close to O(n) time on nearly sorted data, because it only shifts the few elements that are out of place (O(n + d), where d is the number of inversions). It is also stable: elements with equal keys keep their original order, so a bid placed earlier stays ahead of a later bid with the same amount.

### B. Selection Sort — Top-K Bid Finder

Selection sort works in place, so it needs no extra memory (O(1)). My implementation sorts the whole array and then prints the first three entries, yet the number of swaps stays small: at most n − 1, because it swaps at most once per pass. If we stopped after the first K = 3 passes, it would make at most 3 swaps. Since each pass only swaps once, after finding the maximum, it is economical in memory writes.

### C. Interchange Sort — Price Anomaly Validator

Interchange sort goes through every pair of indices (i, j) and swaps immediately when the earlier price is larger than the later one, which makes it easy to add a `swapCount` counter that measures how much reordering a batch needed. Note that it swaps non-adjacent elements, so the number of swaps reflects direct corrections and is not equal to the number of inversions. Although it is O(n²), it is perfectly acceptable here because each batch has at most about 50 records (at most 50 × 49 / 2 = 1,225 comparisons), so it runs almost instantly.

### D. Bubble Sort (early stop) — Stabilization Detector

The system needs a quick check of whether a price list has stabilized (is already in order) after fluctuations. With the `swapped` flag, if the very first pass finds no pair to swap, the algorithm stops immediately in O(n) time and reports `STABLE`, avoiding useless extra passes.

### E. Quick Sort — Full Historical Sorter

For a historical file with 100,000 bids, O(n²) algorithms would be very slow, so we need Quick Sort, whose average complexity is O(n log n). Choosing the pivot as the median of three elements (first, middle, last) prevents the slowdown that a fixed first or last pivot suffers on data that is already sorted or reversed.

---

## 2. Quick Sort Runtime on 100,000 Bids

- **Measured runtime (with `-O2`):** 29.0319 ms (matches `screenshot_runtime.png`)
- **Machine:** Lenovo Legion 5 (2025) — Windows 11 (64-bit), Intel Core i7, NVIDIA RTX 5060, 16 GB RAM, 512 GB SSD
- **Compile command:** `g++ -std=c++17 -O2 auctionhub.cpp -o auctionhub.exe`
- **Verification:** The `isSorted()` helper function iterates through all adjacent pairs `(i - 1, i)` from index `1` to `bids.size() - 1` using `compareBids(bids[i], bids[i - 1])`. If any element violates the ascending `amount` (and ascending `timestamp` tie-breaker) order, it returns `false`; otherwise, `main()` prints `Verification (100,000 bids): SORTED`.
- **Effect of the `-O2` flag:** `-O2` turns on compiler optimizations (such as inlining `compareBids()` and optimizing loop registers inside `partition()`), significantly reducing execution time compared to an unoptimized build (`-O0`).

---

## 3. A Bug I Encountered

- **What happened:** When I first wrote the code, the struct and function names did not match the interface required by the assignment. I used a different struct name instead of `struct Bid`, and function names such as `taskA_InsertionSort` instead of the required signatures `insertionSort`, `selectionSort`, `interchangeSort`, `bubbleSortEarlyStop`, `quickSort`, and `quickSortWrapper`. Code with the wrong names would not compile against the starter code or an automatic grader.
- **How it was diagnosed:** I asked an LLM to review my Task A–D code (prompt #3 in Section 4). The review pointed out that the struct and function names did not match the starter code, so I compared each function against the required signatures one by one.
- **How I fixed it:** I changed the data structure to `struct Bid`, renamed every function to the exact required signature, and unified the comparison logic into a single `compareBids()` helper (`amount` ascending first, then `timestamp` ascending) used by `medianOfThree()`, `partition()`, and `isSorted()`.

---

## 4. LLM Prompts Used

| # | Prompt (original → English) | Zone | Why |
|---|---|---|---|
| 1 | *"bài này yêu cầu gì vậy"* (assignment pasted) → "What does this assignment require?" | Yellow | The policy discourages pasting the whole assignment, but I only asked for an explanation of the requirements, not for a solution. |
| 2 | Clarification questions: *"C++ hay C"*, *"nghĩa là thầy yêu cầu tự viết lại 5 thuật toán đúng không"*, *"vừa viết code và vừa giải thích từng dòng à"*, *"tổng hợp vô 1 file luôn à"* → "C++ or C?", "Do I have to write all 5 algorithms myself?", "Do I explain every line while coding?", "Should everything be in one file?" | Green | Questions about the assignment rules and file structure; no algorithm code requested. |
| 3 | *"như này đã ổn và giải thích đúng yêu cầu đề bài chưa"* (my Task A–D code pasted) → "Is this OK, and does it match the assignment?" | Green | A review of code I wrote. It pointed out that my struct and function names did not match the starter code (see section 3). |
| 4 | *"còn cái txt thì tự lựa nguồn hay bạn tạo giúp"* → "For the .txt files, should I find a source or can you create them?" | Green | A utility task (generating random test data with `std::mt19937`), which the assignment lists as OK. |
| 5 | *"kiểm tra giúp mình"* (my `auctionhub.cpp` and data files uploaded) → "Please check this for me." | Green | A review request; I received a list of issues to fix myself. |
| 6 | *"cái REFLECTION.md là mình điền gì vô đó"* → "What do I put in REFLECTION.md?" | Green | I asked for the structure and guidance only. |
| 7 | Record-keeping questions: *"làm sao để bạn biết được mình dùng LLM…"*, *"bạn tổng hợp prompt trong đoạn chat này đi…"*, *"đúng 3 prompt thôi à"* → "How can you know I used an LLM…", "Please compile the prompts from this chat…", "Only 3 prompts?" | Green (non-technical) | Questions about how LLM use is evaluated and documented, unrelated to the code. |
| 8 | Review and translation rounds on my reflection draft: *"bạn kiểm tra lại… giúp mình dịch tiếng việt sang tiếng anh"*, *"mình viết lại rồi, bạn tổng hợp lại prompt trong đoạn chat nha, xong rồi dịch sang tiếng anh"*, *"kiểm tra lại lần cuối, tạo file Reflection.md luôn"* → "Re-check my draft and translate it to English", "I rewrote it; add section 4, then translate", "Final check, translate, add section 4, and create the REFLECTION.md file" | Yellow | I wrote the Vietnamese draft. The LLM pointed out technical errors in it (which I then corrected in my own draft), compiled section 4 from our chat history, translated the text into English, and assembled this file. The ideas and the draft are mine; the English wording and the file assembly were LLM-assisted. |

In this conversation, the LLM did not write any of the five sorting functions of the AuctionHub assignment. It explained requirements, reviewed code that I provided, generated test-data code, and helped with the structure, translation and assembly of this reflection.

---

## 5. Worst-Case Complexity of Quick Sort with Median-of-Three

* **Answer:** It is still **O(n²)** in the worst case.
* **Reason:** Median-of-three avoids the worst case on common inputs such as arrays that are already sorted or reversed. For distinct values, the median of three elements is never the absolute minimum or maximum of the segment, so it never splits the array into 0 and n − 1 elements. However, it only inspects three fixed positions (`lo`, `mid`, `hi`). An adversarially constructed input, in which these three positions contain the smallest and second-smallest values (or the largest and second-largest) of the segment at every recursion step, forces a very unbalanced split of about 1 and n − 2 elements. This repeats for about n/2 levels of recursion, each costing O(n), so the total cost is still O(n²).
