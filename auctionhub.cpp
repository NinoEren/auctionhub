#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>

using namespace std;

// Cấu trúc dữ liệu một lượt đấu giá (Bid) theo đúng yêu cầu đề bài
struct Bid {
    string bidderId;
    double amount;
    long long timestamp;
    string auctionId;
};

// Hàm đọc danh sách Bid từ tệp văn bản (định dạng mỗi dòng: bidderId amount timestamp auctionId)
vector<Bid> loadBids(const string& filename) {
    vector<Bid> bids;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Khong the mo tep: " << filename << "\n";
        return bids;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        Bid item;
        if (iss >> item.bidderId >> item.amount >> item.timestamp >> item.auctionId) {
            bids.push_back(item);
        }
    }
    file.close();
    return bids;
}

// Hàm nạp chồng (overload) hỗ trợ trường hợp hàm gọi truyền vector<Bid>& vào tham số
bool loadBids(const string& filename, vector<Bid>& bids) {
    bids = loadBids(filename);
    return !bids.empty();
}

// Hàm in danh sách Bid (mặc định in toàn bộ nếu limit = -1)
void printBids(const vector<Bid>& bids, int limit = -1) {
    if (bids.empty()) {
        cout << "  (Danh sach rong)\n";
        return;
    }
    int count = (limit == -1 || limit > (int)bids.size()) ? (int)bids.size() : limit;
    for (int i = 0; i < count; ++i) {
        cout << "  [" << bids[i].bidderId << "] Auction: " << bids[i].auctionId
             << " | Amount: " << fixed << setprecision(2) << bids[i].amount
             << " | Timestamp: " << bids[i].timestamp << "\n";
    }
}

// Hàm so sánh kép: tăng dần theo amount, bằng nhau thì tăng dần theo timestamp
bool compareBids(const Bid& a, const Bid& b) {
    if (a.amount != b.amount)
        return a.amount < b.amount;
    return a.timestamp < b.timestamp;
}

// Hàm kiểm tra danh sách đã được sắp xếp đúng thứ tự chưa (duyệt từng cặp liền kề)
bool isSorted(const vector<Bid>& bids) {
    for (size_t i = 1; i < bids.size(); ++i) {
        if (compareBids(bids[i], bids[i - 1])) {
            return false;
        }
    }
    return true;
}

// TASK A: INSERTION SORT
// Yêu cầu: Tăng dần theo amount; nếu bằng nhau thì tăng dần theo timestamp
void insertionSort(vector<Bid>& bids) {
    int n = (int)bids.size();
    for (int i = 1; i < n; ++i) {
        Bid currentBid = bids[i];
        int j = i - 1;

        // So sánh kép: ưu tiên amount tăng dần, nếu amount bằng nhau thì xét timestamp tăng dần
        // Giữ nguyên thứ tự tương đối khi bằng nhau (đảm bảo tính ổn định - stable)
        while (j >= 0 && (bids[j].amount > currentBid.amount ||
               (bids[j].amount == currentBid.amount && bids[j].timestamp > currentBid.timestamp))) {
            bids[j + 1] = bids[j];
            j--;
        }
        bids[j + 1] = currentBid;
    }
}

// TASK B: SELECTION SORT
// Yêu cầu: Giảm dần theo amount, sắp xếp tại chỗ (in-place, không dùng vector phụ), in Top 3
void selectionSort(vector<Bid>& bids) {
    int n = (int)bids.size();
    // Sắp xếp tại chỗ (in-place) với bộ nhớ phụ O(1)
    for (int i = 0; i < n - 1; ++i) {
        int maxIndex = i; // Vị trí phần tử có amount lớn nhất trong đoạn [i..n-1]
        for (int j = i + 1; j < n; ++j) {
            if (bids[j].amount > bids[maxIndex].amount) {
                maxIndex = j;
            }
        }
        if (maxIndex != i) {
            swap(bids[i], bids[maxIndex]);
        }
    }

    cout << "--- Task B: Selection Sort (Top 3 Highest Amounts) ---\n";
    printBids(bids, 3);
}

// TASK C: INTERCHANGE SORT
// Yêu cầu: Tăng dần theo amount, đếm và in tổng số swap
void interchangeSort(vector<Bid>& bids) {
    int n = (int)bids.size();
    long long totalSwaps = 0; // Đếm tổng số lần hoán đổi

    for (int i = 0; i < n - 1; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (bids[i].amount > bids[j].amount) {
                swap(bids[i], bids[j]);
                totalSwaps++;
            }
        }
    }

    cout << "--- Task C: Interchange Sort ---\n";
    cout << "Total swaps: " << totalSwaps << "\n";
}

// TASK D: BUBBLE SORT + EARLY STOP
// Yêu cầu: Dùng cờ swapped; trả về true nếu lượt đầu tiên không có swap (đã sắp xếp),
//          in STABLE / UNSTABLE
bool bubbleSortEarlyStop(vector<Bid>& bids) {
    int n = (int)bids.size();
    bool alreadySorted = true; // Mặc định mảng đã có thứ tự (STABLE)

    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false; // Cờ kiểm tra có hoán đổi trong lượt duyệt thứ i hay không

        for (int j = 0; j < n - i - 1; ++j) {
            if (bids[j].amount > bids[j + 1].amount) {
                swap(bids[j], bids[j + 1]);
                swapped = true;
            }
        }

        // Nếu ngay lượt duyệt đầu tiên (i == 0) phát sinh hoán đổi -> mảng chưa sắp xếp sẵn
        if (i == 0 && swapped) {
            alreadySorted = false;
        }

        // Dừng sớm (early stop) nếu không còn cặp nào hoán đổi
        if (!swapped) {
            break;
        }
    }

    cout << "--- Task D: Bubble Sort Early Stop ---\n";
    cout << (alreadySorted ? "STABLE" : "UNSTABLE") << "\n";
    return alreadySorted;
}

// TASK E: QUICK SORT (MEDIAN-OF-THREE & CHRONO)
// Yêu cầu: Pivot median-of-three, tăng dần theo amount rồi timestamp,
//          có hàm quickSortWrapper, đo thời gian bằng chrono (ms)

// Chọn pivot theo Median-of-Three (trung vị của 3 phần tử left, mid, right)
// Hạn chế trường hợp suy biến O(n^2) trên dữ liệu đã sắp xếp hoặc gần sắp xếp
int medianOfThree(vector<Bid>& bids, int left, int right) {
    int mid = left + (right - left) / 2;

    if (compareBids(bids[mid], bids[left]))
        swap(bids[left], bids[mid]);
    if (compareBids(bids[right], bids[left]))
        swap(bids[left], bids[right]);
    if (compareBids(bids[right], bids[mid]))
        swap(bids[mid], bids[right]);

    // Lúc này bids[left] <= bids[mid] <= bids[right]
    // Đưa phần tử trung vị (bids[mid]) về cuối (right) để làm pivot cho phân hoạch Lomuto
    swap(bids[mid], bids[right]);
    return right;
}

// Phân hoạch Lomuto sử dụng pivot từ medianOfThree
int partition(vector<Bid>& bids, int left, int right) {
    int pivotIndex = medianOfThree(bids, left, right);
    Bid pivot = bids[pivotIndex];
    int i = left - 1;

    for (int j = left; j < right; ++j) {
        if (compareBids(bids[j], pivot)) {
            i++;
            swap(bids[i], bids[j]);
        }
    }
    swap(bids[i + 1], bids[right]);
    return i + 1;
}

// Hàm đệ quy Quick Sort đúng chữ ký starter: quickSort(vector<Bid>&, int left, int right)
void quickSort(vector<Bid>& bids, int left, int right) {
    if (left < right) {
        int pivotPos = partition(bids, left, right);
        quickSort(bids, left, pivotPos - 1);
        quickSort(bids, pivotPos + 1, right);
    }
}

// Hàm bao quickSortWrapper đo thời gian thực thi bằng thư viện <chrono> (ms)
void quickSortWrapper(vector<Bid>& bids) {
    auto startTime = chrono::high_resolution_clock::now();

    if (!bids.empty()) {
        quickSort(bids, 0, (int)bids.size() - 1);
    }

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> durationMs = endTime - startTime;

    cout << "--- Task E: Quick Sort (Median-of-Three) ---\n";
    cout << "Total bids sorted: " << bids.size() << "\n";
    cout << "Execution time: " << fixed << setprecision(4) << durationMs.count() << " ms\n";
}

// Hàm kiểm thử các trường hợp biên (Edge cases) cho toàn bộ Task A - E
void runEdgeCaseTests() {
    cout << "--- KIEM THU CAC TRUONG HOP BIEN (EDGE CASES) ---\n";

    // 1. Mảng rỗng
    cout << "\n[Edge Case 1 - Mang rong]\n";
    vector<Bid> emptyBids;
    insertionSort(emptyBids);
    selectionSort(emptyBids);
    interchangeSort(emptyBids);
    bool resEmpty = bubbleSortEarlyStop(emptyBids);
    quickSortWrapper(emptyBids);
    cout << "Bubble return: " << (resEmpty ? "true" : "false")
         << " | QuickSort verify: " << (isSorted(emptyBids) ? "SORTED" : "NOT SORTED") << "\n";

    // 2. Mảng 1 phần tử
    cout << "\n[Edge Case 2 - Mang 1 phan tu]\n";
    vector<Bid> singleBid = {{"alice", 150.00, 1700000100, "AUC-01"}};
    insertionSort(singleBid);
    selectionSort(singleBid);
    interchangeSort(singleBid);
    bool resSingle = bubbleSortEarlyStop(singleBid);
    quickSortWrapper(singleBid);
    cout << "Bubble return: " << (resSingle ? "true" : "false")
         << " | QuickSort verify: " << (isSorted(singleBid) ? "SORTED" : "NOT SORTED") << "\n";

    // 3. Các bid trùng amount nhưng khác timestamp
    cout << "\n[Edge Case 3 - Trung amount, khac timestamp]\n";
    vector<Bid> sameAmountBids = {
        {"user3", 300.00, 1700000300, "AUC-02"},
        {"user1", 300.00, 1700000100, "AUC-02"},
        {"user2", 300.00, 1700000200, "AUC-02"}
    };
    vector<Bid> tieInsertion = sameAmountBids;
    vector<Bid> tieQuick = sameAmountBids;
    insertionSort(tieInsertion);
    quickSortWrapper(tieQuick);
    cout << "Insertion Sort (ky vong user1 -> user2 -> user3):\n";
    printBids(tieInsertion);
    cout << "QuickSort verify: " << (isSorted(tieQuick) ? "SORTED" : "NOT SORTED") << "\n";

    // 4. Mảng đã sắp xếp sẵn
    cout << "\n[Edge Case 4 - Mang da sap xep]\n";
    vector<Bid> sortedBids = {
        {"b1", 100.00, 1000, "AUC-03"},
        {"b2", 200.00, 1001, "AUC-03"},
        {"b3", 300.00, 1002, "AUC-03"},
        {"b4", 400.00, 1003, "AUC-03"}
    };
    vector<Bid> sortedInterchange = sortedBids;
    vector<Bid> sortedBubble = sortedBids;
    vector<Bid> sortedQuick = sortedBids;
    interchangeSort(sortedInterchange);
    bool resSorted = bubbleSortEarlyStop(sortedBubble);
    quickSortWrapper(sortedQuick);
    cout << "Bubble return: " << (resSorted ? "true" : "false")
         << " | QuickSort verify: " << (isSorted(sortedQuick) ? "SORTED" : "NOT SORTED") << "\n";

    // 5. Mảng đảo ngược
    cout << "\n[Edge Case 5 - Mang dao nguoc]\n";
    vector<Bid> reversedBids = {
        {"b4", 400.00, 1003, "AUC-03"},
        {"b3", 300.00, 1002, "AUC-03"},
        {"b2", 200.00, 1001, "AUC-03"},
        {"b1", 100.00, 1000, "AUC-03"}
    };
    vector<Bid> revInterchange = reversedBids;
    vector<Bid> revBubble = reversedBids;
    vector<Bid> revQuick = reversedBids;
    interchangeSort(revInterchange);
    bool resReversed = bubbleSortEarlyStop(revBubble);
    quickSortWrapper(revQuick);
    cout << "Bubble return: " << (resReversed ? "true" : "false")
         << " | QuickSort verify: " << (isSorted(revQuick) ? "SORTED" : "NOT SORTED") << "\n\n";
}

// MAIN: KIỂM THỬ TOÀN BỘ TASK A - E TRÊN SMALL.TXT VÀ LARGE.TXT (100,000 BIDS)
int main() {
    vector<Bid> smallBids = loadBids("test_data/small.txt");
    if (smallBids.empty()) {
        cerr << "Vui long dam bao tep test_data/small.txt ton tai va co du lieu.\n";
        return 1;
    }

    cout << "--- DU LIEU BAN DAU (test_data/small.txt: " << smallBids.size() << " bids) ---\n";
    printBids(smallBids);
    cout << "\n";

    // Task A: Insertion Sort
    vector<Bid> insertionBids = smallBids;
    insertionSort(insertionBids);
    cout << "--- Task A: Insertion Sort (amount tang, timestamp tang) ---\n";
    printBids(insertionBids);
    cout << "\n";

    // Task B: Selection Sort
    vector<Bid> selectionBids = smallBids;
    selectionSort(selectionBids);
    cout << "\n";

    // Task C: Interchange Sort
    vector<Bid> interchangeBids = smallBids;
    interchangeSort(interchangeBids);
    cout << "\n";

    // Task D: Bubble Sort + Early Stop
    vector<Bid> bubbleBids = smallBids;
    cout << "[Lan 1 - Mang chua sap xep]\n";
    bool firstRunSorted = bubbleSortEarlyStop(bubbleBids);
    cout << "Return value: " << (firstRunSorted ? "true" : "false") << "\n";

    cout << "[Lan 2 - Mang da sap xep]\n";
    bool secondRunSorted = bubbleSortEarlyStop(bubbleBids);
    cout << "Return value: " << (secondRunSorted ? "true" : "false") << "\n";

    cout << "[Lan 3 - Mang dao nguoc (Reversed)]\n";
    reverse(bubbleBids.begin(), bubbleBids.end());
    bool thirdRunSorted = bubbleSortEarlyStop(bubbleBids);
    cout << "Return value: " << (thirdRunSorted ? "true" : "false") << "\n\n";

    // Task E: Quick Sort (Median-of-Three) trên dữ liệu nhỏ
    vector<Bid> quickSmallBids = smallBids;
    quickSortWrapper(quickSmallBids);
    cout << "Verification (small.txt): " << (isSorted(quickSmallBids) ? "SORTED" : "NOT SORTED") << "\n";
    printBids(quickSmallBids, 5);
    cout << "\n";

    // Task E: Benchmark Quick Sort trên 100,000 bids (test_data/large.txt)
    vector<Bid> largeBids = loadBids("test_data/large.txt");
    if (!largeBids.empty()) {
        cout << "--- BENCHMARK 100,000 BIDS (test_data/large.txt) ---\n";
        quickSortWrapper(largeBids);
        cout << "Verification (100,000 bids): " << (isSorted(largeBids) ? "SORTED" : "NOT SORTED") << "\n";
        cout << "Top 5 bids sau khi sap xep:\n";
        printBids(largeBids, 5);
        cout << "\n";
    }

    // Kiểm thử các ca biên
    runEdgeCaseTests();

    return 0;
}