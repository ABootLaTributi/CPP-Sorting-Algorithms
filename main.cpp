#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <vector>

using namespace std;
using std::cout;
using std::endl;

using std::clock_t;
const int CLOCKS_PER_MS = CLOCKS_PER_SEC/1000; //clock per milliseconds

#include <chrono>
using std::chrono::steady_clock;
using std::chrono::microseconds;
using std::chrono::time_point;
using std::chrono::high_resolution_clock;
using std::chrono::duration_cast;

const int NUMBERS_SIZE = 50000;

int genRandInt(int low, int high) {
   return low + rand() % (high - low + 1);
}

void fillArrays(int arr1[], int arr2[],int arr3[]) {
  for(int i = 0; i < NUMBERS_SIZE; ++i){
    arr1[i] = genRandInt(0,NUMBERS_SIZE);
    arr2[i] = arr1[i];
    arr3[i] = arr1[i];
  }
}

void QPartition(int numbers[], int low, int high) {
}

void Quicksort_midpoint(int numbers[], int i, int k) {
  if (i >= k)
  {
    return;
  }

  int theIndex = (i + k) / 2;
  int theValue = numbers[theIndex];
  int l = i;
  int h = k;

  while (l <= h)
    {
      while (numbers[l] < theValue)
        {
          ++l;
        }
      
      while (numbers[h] > theValue)
        {
          --h;
        }
      
      if (l <= h)
      {
        int temp = numbers[l];
        numbers[l] = numbers[h];
        numbers[h] = temp;
        ++l;
        --h;
      }
      
    }
  if (i < h)
  {
    Quicksort_midpoint(numbers, i, h);
  }

  if (l < k)
  {
    Quicksort_midpoint(numbers, l, k);
  }
}

void Quicksort_medianOfThree(int numbers[], int i, int k) {
  if (i >= k)
  {
    return;
  }

  //This helps to find the median of the three numbers
auto medianOfThree = [] (int a, int b, int c)
  {
    if ((a > b) != (a > c))
    {
      return a;
    }
    else if ((b > a) != (b > c))
    {
      return b;
    }
    else
    {
      return c;
    }
  };
  
  int mid = (i + k) / 2;

  //theValue finds the median of the three numbers
  int theValue = medianOfThree(numbers[i], numbers[mid], numbers[k]);

  //Partitioning
  int l = i;
  int h = k;

  while (l <= h)
    {
      while (numbers[l] < theValue)
        {
          ++l;
        }

      while (numbers[h] > theValue)
        {
          --h;
        }

      if (l <= h)
      {
        swap(numbers[l], numbers[h]);
        ++l;
        --h;
      }
    }
  if (i < h)
  {
    Quicksort_midpoint(numbers, i, h);
  }
  if (l < k)
  {
    Quicksort_midpoint(numbers, l, k);
  }
}

void InsertionSort(int numbers[], int numbersSize) {
  for (int i = 1; i < numbersSize; ++i)
    {
      int key = numbers[i];
      int j = i - 1;

      while (j >= 0 && numbers[j] > key)
        {
          numbers[j + 1] = numbers[j];
          --j;
        }
      numbers[j + 1] = key;
    }
  
}

static void BubbleSort(int numbers[], int n);

static void MergeSort(int numbers[], int left, int right);

static bool is_sorted(int numbers[], int numbersSize) {
  if (numbersSize <= 0) return true;
  int last = numbers[0];
  for(int i=0; i < numbersSize; ++i) {
    int curr = numbers[i];
    if (curr < last) return false;
    last = curr;
  }
  return true;
}

static void copy_vector_into_array(const std::vector<int>& source, int array[]) {
  for(int i=0;i<static_cast<int>(source.size()); ++i) {
    array[i] = source[i];
  }
}

static void RadixSort(int numbers[], int size);

int main() {
  std::vector<int> sample;
  sample.reserve(NUMBERS_SIZE);
  for(int i=0; i<NUMBERS_SIZE; ++i) {
    sample.push_back(rand() % (NUMBERS_SIZE + 1));
  }

  int test_sizes[4] = { 10, 100, 1000, 50000 };
  int test_array[NUMBERS_SIZE];
  for(int i=0; i<4; ++i) {
    int size = test_sizes[i];
    cout << endl;
    cout << "-------------------- size " << size << " --------------------" << endl;

    // BUBBLE SORT
    {
      copy_vector_into_array(sample, test_array);

      time_point<steady_clock> start = steady_clock::now();
      clock_t Start = clock();
      BubbleSort(test_array, size);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for bubble sort " << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }

    // MERGE SORT
    {
      copy_vector_into_array(sample, test_array);

      time_point<steady_clock> start = steady_clock::now();
      clock_t Start = clock();
      MergeSort(test_array, 0, size-1);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for merge sort " << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }

    // RADIX SORT
    {
      copy_vector_into_array(sample, test_array);

      time_point<steady_clock> start = steady_clock::now();
      clock_t Start = clock();
      RadixSort(test_array, size);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;

      time_point<steady_clock> stop = steady_clock::now();
      microseconds duration = duration_cast<microseconds>(stop - start);
      cout << duration.count() << " ms for radix sort " << endl;
      cout << "Sort is " << ((is_sorted(test_array,size))?"GOOD":"BAD") << endl;
    }
  }

  return 0;
}

static void BubbleSort(int numbers[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    for (int j = 0; j < n - i - 1; ++j) {
      if (numbers[j] > numbers[j + 1]) {
  std::swap(numbers[j], numbers[j + 1]);
      }
    }
  }
}

static void merge(int numbers[], int start, int mid, int end) {
  int start2 = mid + 1;

  // If the direct merge is already sorted
  if (numbers[mid] <= numbers[start2]) {
    return;
  }

  // Two pointers to maintain start of both sub-arrays to merge
  while (start <= mid && start2 <= end) {

    // If element 1 is in right place
    if (numbers[start] <= numbers[start2]) {
      start++;
    } else {
      int value = numbers[start2];
      int index = start2;

      // Shift all the elements between element 1
      // element 2, right by 1.
      while (index != start) {
  numbers[index] = numbers[index - 1];
  index--;
      }
      numbers[start] = value;

      // Update all the pointers
      start++;
      mid++;
      start2++;
    }
  }
}

static void MergeSort(int numbers[], int left, int right) {
  if (left < right) {
    int mid = (left + right)/2;
    MergeSort(numbers, left, mid);
    MergeSort(numbers, mid+1, right);
    merge(numbers, left, mid, right);
  }
}

static void RadixSort(int numbers[], int size) {

  int divisor = 1;
  bool more = true;
  for(int pass=0; more ; pass++) {

    std::vector< std::vector<int> > buckets(10);
    for(int i=0;i<10;++i) buckets[i].reserve(NUMBERS_SIZE);


    more = false;
    for(int i=0; i<size; ++i) {
      int digit = (numbers[i]/divisor)%10;
      if (numbers[i]/divisor/10 > 0) more = true;
      buckets[digit].push_back(numbers[i]);
    }
    divisor *= 10;

    // Copy the buckets back into numbers
    int index = 0;
    for(int i=0; i<10; ++i) {
      const std::vector<int>& bucket = buckets[i];
      for(int j=0; j<static_cast<int>(bucket.size()); ++j) {
  numbers[index++] = bucket[j];
      }
    }
  }
}
