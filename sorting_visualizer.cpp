// Sorting Visualizer (beginner level)
#include<iostream>
#include<string>
#include<iomanip>    // for setw()
using namespace std;

const int Max = 20;
int a[Max];
int n;
int step;
int comparisons;
int swaps;
int writes;       // used by merge sort

// index 1 to 5 matches the menu number
string names[]   = {"", "Bubble Sort", "Selection Sort", "Insertion Sort", "Merge Sort", "Quick Sort"};
string best[]    = {"", "O(n^2)", "O(n^2)", "O(n)", "O(n log n)", "O(n log n)"};
string average[] = {"", "O(n^2)", "O(n^2)", "O(n^2)", "O(n log n)", "O(n log n)"};
string worst[]   = {"", "O(n^2)", "O(n^2)", "O(n^2)", "O(n log n)", "O(n^2)"};
string space[]   = {"", "O(1)", "O(1)", "O(1)", "O(n)", "O(log n)*"};

void printArray()
{
    for(int i=0; i<n; i++)
        cout << a[i] << " ";
    cout << endl;
}

void showStep(string message)
{
    step++;
    cout << "Step " << step << " (" << message << "): ";
    printArray();
}

void swapValues(int i, int j)
{
    int x = a[i];
    int y = a[j];
    a[i] = y;
    a[j] = x;
    swaps++;
    showStep("swap " + to_string(x) + " and " + to_string(y));
}

// returns true if a[i] is bigger than a[j]
bool isBigger(int i, int j)
{
    comparisons++;
    return a[i] > a[j];
}

void bubbleSort()
{
    for(int i=0; i<n-1; i++)
        for(int j=0; j<n-1-i; j++)
            if(isBigger(j, j+1))
                swapValues(j, j+1);
}

void selectionSort()
{
    for(int i=0; i<n-1; i++)
    {
        int small = i;
        for(int j=i+1; j<n; j++)
            if(isBigger(small, j))
                small = j;
        if(small != i)
            swapValues(i, small);
    }
}

void insertionSort()
{
    for(int i=1; i<n; i++)
        for(int j=i; j>0 && isBigger(j-1, j); j--)
            swapValues(j-1, j);
}

void merge(int low, int mid, int high)
{
    int temp[Max];
    int i = low, j = mid+1, k = 0;

    while(i <= mid && j <= high)
    {
        if(isBigger(i, j))
            temp[k++] = a[j++];
        else
            temp[k++] = a[i++];
    }
    while(i <= mid)
        temp[k++] = a[i++];
    while(j <= high)
        temp[k++] = a[j++];

    for(int p=0; p<k; p++)
    {
        a[low+p] = temp[p];
        writes++;
    }
    showStep("merge positions " + to_string(low+1) + " to " + to_string(high+1));
}

void mergeSort(int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;
        mergeSort(low, mid);
        mergeSort(mid+1, high);
        merge(low, mid, high);
    }
}

int partition(int low, int high)
{
    int i = low;                     // last element is the pivot
    for(int j=low; j<high; j++)
        if(isBigger(high, j))
        {
            if(i != j)
                swapValues(i, j);
            i++;
        }
    if(i != high)
        swapValues(i, high);
    return i;
}

void quickSort(int low, int high)
{
    if(low < high)
    {
        int p = partition(low, high);
        quickSort(low, p-1);
        quickSort(p+1, high);
    }
}

// reset the counters and run one algorithm on array a
void runSort(int choice)
{
    step = 0;
    comparisons = 0;
    swaps = 0;
    writes = 0;

    if(choice == 1)
        bubbleSort();
    else if(choice == 2)
        selectionSort();
    else if(choice == 3)
        insertionSort();
    else if(choice == 4)
        mergeSort(0, n-1);
    else
        quickSort(0, n-1);
}

// reads the size and the numbers, returns false if input is invalid
bool readArray()
{
    cout << "Enter number of elements (2 to " << Max << ") ";
    if(!(cin >> n))
        return false;
    while(n < 2 || n > Max)
    {
        cout << "Wrong size, enter again ";
        if(!(cin >> n))
            return false;
    }

    cout << "Enter " << n << " numbers ";
    for(int i=0; i<n; i++)
        if(!(cin >> a[i]))
            return false;
    return true;
}

void sortSection(int choice)
{
    if(!readArray())
        return;

    cout << "\nOriginal array: ";
    printArray();
    cout << endl;

    runSort(choice);

    cout << "\n----- " << names[choice] << " Result -----" << endl;
    cout << "Sorted array    : ";
    printArray();
    cout << "Comparisons     : " << comparisons << endl;
    if(choice == 4)
        cout << "Array writes    : " << writes << endl;
    else
        cout << "Swaps           : " << swaps << endl;
    cout << "Time complexity : Best " << best[choice] << ", Average " << average[choice]
         << ", Worst " << worst[choice] << endl;
    cout << "Space complexity: " << space[choice] << endl;
}

// prints which algorithm (or algorithms) has the largest or fewest value
// a value of -1 means "not used" and is skipped (merge sort has no swaps)
void showResult(int selected[], int value[], int count, string what, bool largest)
{
    int result = -1;
    int used = 0;
    for(int k=0; k<count; k++)
    {
        if(value[k] == -1)
            continue;
        used++;
        if(result == -1 || (largest && value[k] > result) || (!largest && value[k] < result))
            result = value[k];
    }

    string winner[5];
    int total = 0;
    for(int k=0; k<count; k++)
        if(value[k] == result)
            winner[total++] = names[selected[k]];

    string type = largest ? "largest number of " : "fewest ";

    if(used == 1)
    {
        if(!largest)         // print this only once
            cout << "Only " << winner[0] << " uses " << what << " here (" << result << ")." << endl;
        return;
    }

    // all values are equal, so there is no largest or fewest
    if(total == used)
    {
        if(!largest)
            cout << "All compared algorithms have the same number of " << what
                 << " (" << result << ")." << endl;
        return;
    }

    if(total == 1)
        cout << winner[0] << " has the " << type << what;
    else
    {
        if(total == 2)
            cout << "Both " << winner[0] << " and " << winner[1];
        else
        {
            for(int i=0; i<total-1; i++)
                cout << winner[i] << ", ";
            cout << "and " << winner[total-1];
        }
        cout << " have the same " << type << what;
    }
    cout << " (" << result << ")." << endl;
}

void compareSection()
{
    int count;
    cout << "\n----- COMPARE SECTION -----" << endl;
    cout << "How many algorithms to compare (2 to 5) ";
    if(!(cin >> count))
        return;
    while(count < 2 || count > 5)
    {
        cout << "Enter a number from 2 to 5 ";
        if(!(cin >> count))
            return;
    }

    int selected[5];
    bool used[6] = {false};
    if(count == 5)
    {
        for(int i=0; i<5; i++)
            selected[i] = i+1;
    }
    else
    {
        cout << "1.Bubble  2.Selection  3.Insertion  4.Merge  5.Quick" << endl;
        cout << "Enter " << count << " different choices ";
        for(int i=0; i<count; i++)
        {
            if(!(cin >> selected[i]))
                return;
            if(selected[i] < 1 || selected[i] > 5 || used[selected[i]])
            {
                cout << "Wrong or repeated choice, enter again ";
                i--;
            }
            else
                used[selected[i]] = true;
        }
    }

    if(!readArray())
        return;

    // keep a copy so every algorithm gets the same input
    int original[Max];
    for(int i=0; i<n; i++)
        original[i] = a[i];

    cout << "\nOriginal array: ";
    printArray();

    int comp[5], sw[5], wr[5], steps[5];

    // first show the steps of each algorithm and save its counts
    for(int k=0; k<count; k++)
    {
        for(int i=0; i<n; i++)
            a[i] = original[i];

        int c = selected[k];
        cout << "\n----- " << names[c] << " Steps -----" << endl;
        runSort(c);
        if(step == 0)
            cout << "No changes needed" << endl;
        cout << "Result: ";
        printArray();

        comp[k] = comparisons;
        sw[k] = swaps;
        wr[k] = writes;
        steps[k] = step;
    }

    // then show all the counts together
    cout << "\n===== COMPARISON =====" << endl;
    cout << left << setw(18) << "Algorithm" << setw(14) << "Comparisons"
         << setw(8) << "Swaps" << setw(8) << "Writes" << "Steps" << endl;
    cout << string(59, '-') << endl;

    for(int k=0; k<count; k++)
    {
        int c = selected[k];
        cout << setw(18) << names[c] << setw(14) << comp[k];
        if(c == 4)
            cout << setw(8) << "-" << setw(8) << wr[k];
        else
            cout << setw(8) << sw[k] << setw(8) << "-";
        cout << steps[k] << endl;
    }

    cout << "\nSorted array: ";
    printArray();

    cout << "\nComplexity" << endl;
    cout << setw(18) << "Algorithm" << setw(13) << "Best" << setw(13) << "Average"
         << setw(13) << "Worst" << "Space" << endl;
    cout << string(66, '-') << endl;
    for(int k=0; k<count; k++)
    {
        int c = selected[k];
        cout << setw(18) << names[c] << setw(13) << best[c] << setw(13) << average[c]
             << setw(13) << worst[c] << space[c] << endl;
    }
    cout << "* average case" << endl;

    cout << "\nConclusion" << endl;
    showResult(selected, steps, count, "steps", false);
    showResult(selected, steps, count, "steps", true);

    // merge sort does not swap, so leave it out of the swap results
    for(int k=0; k<count; k++)
        if(selected[k] == 4)
            sw[k] = -1;
    showResult(selected, sw, count, "swaps", false);
    showResult(selected, sw, count, "swaps", true);

    showResult(selected, comp, count, "comparisons", false);
}

int main()
{
    while(true)
    {
        int choice;
        cout << "\n===== SORTING VISUALIZER =====\n";
        for(int i=1; i<=5; i++)
            cout << i << ". " << names[i] << endl;
        cout << "6. Compare Algorithms\n0. Exit\n";
        cout << "Enter choice ";
        if(!(cin >> choice) || choice == 0)
            break;

        if(choice >= 1 && choice <= 5)
            sortSection(choice);
        else if(choice == 6)
            compareSection();
        else
            cout << "Wrong choice" << endl;
    }
    return 0;
}
