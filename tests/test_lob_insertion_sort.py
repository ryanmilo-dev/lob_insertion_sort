from lob_insertion_sort import guided_insertion_sort

def test_sorted():
    assert guided_insertion_sort([5, 2, 9, 1, 5, 6]) == [1, 2, 5, 5, 6, 9]
    assert guided_insertion_sort([]) == []
    assert guided_insertion_sort([3]) == [3]
    assert guided_insertion_sort([2, 2, 2, 2]) == [2, 2, 2, 2]
    assert guided_insertion_sort([10, -1, 7, 3, 3]) == [-1, 3, 3, 7, 10]
