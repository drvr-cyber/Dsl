def selection_sort(arr):
    data = arr.copy()
    n = len(data)
    for i in range(n - 1):
        min_idx = i
        for j in range(i + 1, n):
            if data[j] < data[min_idx]:
                min_idx = j
        data[i], data[min_idx] = data[min_idx], data[i]
    return data


def bubble_sort(arr):
    data = arr.copy()
    n = len(data)
    for i in range(n - 1):
        swapped = False
        for j in range(n - 1 - i):
            if data[j] > data[j + 1]:
                data[j], data[j + 1] = data[j + 1], data[j]
                swapped = True
        if not swapped:
            break
    return data


def display_top_five(sorted_asc):
    top_five = sorted_asc[-5:][::-1]
    print("Top 5 highest salaries (descending):")
    for rank, sal in enumerate(top_five, start=1):
        print(f"{rank}. {sal:.2f}")


if __name__ == "__main__":
    salaries = [45000.50, 30000.00, 75000.75, 25000.25, 60000.60, 80000.80, 50000.10]

    sel_sorted = selection_sort(salaries)
    print("Selection Sort (ascending):", sel_sorted)
    display_top_five(sel_sorted)

    bub_sorted = bubble_sort(salaries)
    print("\nBubble Sort (ascending):", bub_sorted)
    display_top_five(bub_sorted)
