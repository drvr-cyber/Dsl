#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int linearSearch(const vector<int>& arr, int key) {
    for (int i = 0; i < static_cast<int>(arr.size()); ++i) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const vector<int>& sortedArr, int key) {
    int low = 0;
    int high = static_cast<int>(sortedArr.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sortedArr[mid] == key) {
            return mid;
        } else if (sortedArr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int n, target;
    cout << "Enter number of customer account IDs: ";
    cin >> n;

    vector<int> ids(n);
    cout << "Enter " << n << " account IDs:\n";
    for (int i = 0; i < n; ++i) {
        cin >> ids[i];
    }

    cout << "Enter customer account ID to search: ";
    cin >> target;

    int linIdx = linearSearch(ids, target);
    if (linIdx != -1) {
        cout << "[Linear Search] Found at index " << linIdx << " (position " << (linIdx + 1) << ").\n";
    } else {
        cout << "[Linear Search] Account ID not found.\n";
    }

    vector<int> sortedIds = ids;
    sort(sortedIds.begin(), sortedIds.end());

    int binIdx = binarySearch(sortedIds, target);
    if (binIdx != -1) {
        cout << "[Binary Search on sorted list] Found at sorted index " << binIdx << ".\n";
    } else {
        cout << "[Binary Search on sorted list] Account ID not found.\n";
    }

    return 0;
}
