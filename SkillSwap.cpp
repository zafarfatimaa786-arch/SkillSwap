void swapInts(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// PASS BY REFERENCE: same swap, using references
void swapRef(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// ============================================================
//  2. Recursion + functions with arrays
// ============================================================

// RECURSION: is `skill` present in arr[index ... n-1] ?
bool searchSkill(string arr[], int n, string skill, int index) {
    if (index >= n) return false;                    // base case: not found
    if (arr[index] == skill) return true;            // base case: found
    return searchSkill(arr, n, skill, index + 1);    // recursive call
}
