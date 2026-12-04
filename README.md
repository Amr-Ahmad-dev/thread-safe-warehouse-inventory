<div align="center">

# 📦 Thread-Safe Warehouse Inventory

**A C++ multithreading demo: two threads, one shared stock, zero race conditions.**

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Threads](https://img.shields.io/badge/Multithreading-std::thread-orange?style=for-the-badge)
![Sync](https://img.shields.io/badge/Sync-std::mutex-success?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-blue?style=for-the-badge)

</div>

---

## 📖 Overview

This project simulates a warehouse where **two workers operate on the same inventory at the same time**:

| Thread | Role | Action |
|--------|------|--------|
| 🟢 `stockIn` | Receiving dock | Adds **10** items, 5 times |
| 🔴 `stockOut` | Shipping dock | Removes **5** items, 5 times |

Both threads read and modify the shared `stock` variable. Without synchronization this causes a **race condition** and corrupted data. A `std::mutex` guarantees that only one thread touches the inventory at a time.

---

## ✨ Features

- 🔒 Mutual exclusion with `std::mutex`
- 🧵 Concurrent execution using `std::thread`
- 🛡️ Stock validation: a removal is rejected if there isn't enough inventory
- ⏱️ Simulated work with `std::this_thread::sleep_for`
- ✅ Deterministic final result, whatever the thread interleaving

---

## 🧠 How It Works

```
        ┌──────────────┐                 ┌──────────────┐
        │   stockIn    │                 │   stockOut   │
        │  (+10 × 5)   │                 │   (-5 × 5)   │
        └──────┬───────┘                 └──────┬───────┘
               │          lock()                │
               └──────────►  🔐 mutex  ◄────────┘
                               │
                       ┌───────▼───────┐
                       │  int stock    │  ← critical section
                       └───────────────┘
```

1. A thread calls `mtx.lock()` before touching `stock` (and `cout`).
2. The other thread waits until the mutex is released.
3. The thread updates the stock, prints, and calls `mtx.unlock()`.
4. It sleeps for 100 ms, so the threads interleave.

**Expected final stock:** `100 + (5 × 10) − (5 × 5) = 125` ✅

---

## 🚀 Getting Started

### Prerequisites

- A C++11 (or newer) compiler: `g++` or `clang++`
- POSIX threads support (included on Linux/macOS; use MinGW-w64 or MSVC on Windows)

### Build & Run

```bash
# Clone the repository
git clone https://github.com/<your-username>/thread-safe-warehouse-inventory.git
cd thread-safe-warehouse-inventory

# Compile
g++ -std=c++17 -pthread main.cpp -o warehouse

# Run
./warehouse
```

---

## 🖥️ Sample Output

> The order of lines may differ between runs, since thread scheduling is not deterministic. The final stock never changes.

```
Stock In: Added 10 items. Current Stock: 110
Stock Out: Removed 5 items. Current Stock: 105
Stock In: Added 10 items. Current Stock: 115
Stock Out: Removed 5 items. Current Stock: 110
Stock In: Added 10 items. Current Stock: 120
Stock Out: Removed 5 items. Current Stock: 115
Stock In: Added 10 items. Current Stock: 125
Stock Out: Removed 5 items. Current Stock: 120
Stock In: Added 10 items. Current Stock: 130
Stock Out: Removed 5 items. Current Stock: 125

Final Warehouse Stock: 125
```

---

## 📂 Project Structure

```
thread-safe-warehouse-inventory/
├── main.cpp      # Source code
└── README.md     # Documentation
```

---

## 🎓 Concepts Demonstrated

- **Race conditions** and why they happen
- **Critical sections**
- **Mutual exclusion** with `std::mutex`
- **Thread creation and joining** (`std::thread`, `join()`)
- Safe shared-resource access in concurrent programs

---

## 🔭 Possible Improvements

- [ ] Replace manual `lock()`/`unlock()` with `std::lock_guard` (RAII, exception-safe)
- [ ] Use `std::condition_variable` so `stockOut` waits for stock instead of failing
- [ ] Add more producer/consumer threads
- [ ] Compare with `std::atomic<int>` for the simple counter case
- [ ] Add unit tests

---

## 🤝 Contributing

Contributions, issues, and feature requests are welcome. Feel free to open an issue or submit a pull request.

## 📄 License

Distributed under the MIT License. See `LICENSE` for details.

## 👤 Author

**Your Name**
GitHub: [@your-username](https://github.com/your-username)

---

<div align="center">

⭐ If you found this helpful, consider giving the repo a star!

</div>
