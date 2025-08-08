import random

def guided_insertion_sort(arr):
    """
    Sorts a list using the 'lob_insertion_sort' algorithm:
    - Randomizes the order of extraction from the input array.
    - For each value, estimates the insertion position in the sorted array
      based on its value relative to the current min/max in the sorted array.
    - Refines the position by searching left/right to preserve order.
    """
    n = len(arr)
    if n == 0:
        return []

    random_indices = list(range(n))
    random.shuffle(random_indices)

    # We'll copy so as not to mutate the user's input
    work_arr = arr[:]
    sorted_arr = []

    for idx in random_indices:
        value = work_arr[idx]
        if not sorted_arr:
            sorted_arr.append(value)
            continue

        min_val = min(sorted_arr)
        max_val = max(sorted_arr)
        diff = max_val - min_val if max_val != min_val else 1  # Avoid div by zero

        # Estimate approx index
        ratio = (value - min_val) / diff
        approx_idx = int(ratio * len(sorted_arr))
        approx_idx = min(max(approx_idx, 0), len(sorted_arr))  # Clamp

        # Refine actual index
        if approx_idx == len(sorted_arr):
            sorted_arr.append(value)
        else:
            i = approx_idx
            while i < len(sorted_arr) and value > sorted_arr[i]:
                i += 1
            while i > 0 and value < sorted_arr[i-1]:
                i -= 1
            sorted_arr.insert(i, value)
    return sorted_arr
