#pragma once
#include <vector>
#include <functional>
#include <stdexcept>

/**
 * Sorting and searching algorithms with template support.
 * Demonstrates: templates, lambda/comparator support, algorithm complexity awareness.
 */
namespace Algorithms {

    // ── Merge Sort O(n log n) ──────────────────────────────────────────────
    template <typename T>
    void merge_(std::vector<T>& arr, int left, int mid, int right,
                std::function<bool(const T&, const T&)> cmp) {
        std::vector<T> L(arr.begin() + left, arr.begin() + mid + 1);
        std::vector<T> R(arr.begin() + mid + 1, arr.begin() + right + 1);
        int i = 0, j = 0, k = left;
        while (i < (int)L.size() && j < (int)R.size())
            arr[k++] = cmp(L[i], R[j]) ? L[i++] : R[j++];
        while (i < (int)L.size())  arr[k++] = L[i++];
        while (j < (int)R.size())  arr[k++] = R[j++];
    }

    template <typename T>
    void mergeSort_(std::vector<T>& arr, int left, int right,
                    std::function<bool(const T&, const T&)> cmp) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        mergeSort_(arr, left, mid, cmp);
        mergeSort_(arr, mid + 1, right, cmp);
        merge_(arr, left, mid, right, cmp);
    }

    template <typename T>
    void mergeSort(std::vector<T>& arr,
                   std::function<bool(const T&, const T&)> cmp = std::less<T>()) {
        if (arr.size() > 1) mergeSort_(arr, 0, (int)arr.size() - 1, cmp);
    }

    // ── Quick Sort O(n log n) avg ──────────────────────────────────────────
    template <typename T>
    int partition_(std::vector<T>& arr, int low, int high) {
        T pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; ++j)
            if (arr[j] <= pivot) std::swap(arr[++i], arr[j]);
        std::swap(arr[i + 1], arr[high]);
        return i + 1;
    }

    template <typename T>
    void quickSort_(std::vector<T>& arr, int low, int high) {
        if (low < high) {
            int pi = partition_(arr, low, high);
            quickSort_(arr, low, pi - 1);
            quickSort_(arr, pi + 1, high);
        }
    }

    template <typename T>
    void quickSort(std::vector<T>& arr) {
        if (arr.size() > 1) quickSort_(arr, 0, (int)arr.size() - 1);
    }

    // ── Binary Search O(log n) ─────────────────────────────────────────────
    template <typename T>
    int binarySearch(const std::vector<T>& arr, const T& target) {
        int low = 0, high = (int)arr.size() - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (arr[mid] == target) return mid;
            else if (arr[mid] < target) low = mid + 1;
            else high = mid - 1;
        }
        return -1; // not found
    }

    // ── Two Sum O(n) using hash map ────────────────────────────────────────
    #include <unordered_map>
    std::pair<int,int> twoSum(const std::vector<int>& nums, int target) {
        std::unordered_map<int,int> seen;
        for (int i = 0; i < (int)nums.size(); ++i) {
            int complement = target - nums[i];
            if (seen.count(complement)) return {seen[complement], i};
            seen[nums[i]] = i;
        }
        throw std::runtime_error("No two sum solution found");
    }
}
