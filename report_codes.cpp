//chrono measures the realtime elapsed during execution




#include<bits/stdc++.h>
#include <windows.h>
#define ll long long
using namespace std;
int step = 10;

void randomArray(int n,vector<int>& v) {
    for (int i = 0; i < n; i++) {
        v.push_back(rand() % 2000000); 
    }
}

int partitionbyStart (vector<int> &v, int start, int end) {
    int pivot = v[start];
    int i = start;
    for (int j = start+1; j <= end; j++) {
        if (v[j] < pivot) {
            i++;
            
            int temp = v[i];
            v[i] = v[j];
            v[j] = temp;
        }
    }
    int temp = v[i];
    v[i] = v[start];
    v[start] = temp;
    return i;
}
void quickSortStart (vector<int> &v, int start, int end) {
    if ( end <= start) {
        return;
    }
    int pivot = partitionbyStart(v, start, end);
    quickSortStart(v, start, pivot-1);
    quickSortStart(v, pivot+1, end);
}

// Blum-Floyd-Pratt-Rivest-Tarjan selection algorithm

// Get median of a small group (5 elements or less)
int getMedian(vector<int>& v, int l, int r) {
    sort(v.begin() + l, v.begin() + r + 1);
    return v[l + (r - l) / 2];
}

// Partition function similar to quickselect
int partition(vector<int>& v, int l, int r, int pivot) {
    while (l <= r) {
        while (v[l] < pivot) l++;
        while (v[r] > pivot) r--;
        if (l <= r) {
            swap(v[l], v[r]);
            l++; r--;
        }
    }
    return l;
}

// Main BFPRT selection function
int select(vector<int>& v, int l, int r, int k) {
    if (l == r)
        return v[l];

    // Step 1: divide into groups of 5, find medians
    vector<int> medians;
    for (int i = l; i <= r; i += step) {
        int subRight = min(i + 4, r);
        medians.push_back(getMedian(v, i, subRight));
    }

    // Step 2: get median of medians
    int medianOfMedians = (medians.size() == 1) ? medians[0] : select(medians, 0, medians.size() - 1, medians.size() / 2);

    // Step 3: partition around median of medians
    int pos = partition(v, l, r, medianOfMedians);

    int numLeft = pos - l;
    if (k < numLeft)
        return select(v, l, pos - 1, k);
    else if (k > numLeft)
        return select(v, pos, r, k - numLeft);
    else
        return medianOfMedians;
}

int kthSmallest(vector<int>& arr, int k) {
    return select(arr, 0, arr.size() - 1, k);
}




// Calculating time taken by the process:

double GetProcessCpuTime() {
    FILETIME createTime, exitTime, kernelTime, userTime;
    if (GetProcessTimes(GetCurrentProcess(), &createTime, &exitTime, &kernelTime, &userTime)) {
        // Convert FILETIME to 64-bit integer (100-nanosecond intervals)
        ULARGE_INTEGER user, kernel;
        user.LowPart = userTime.dwLowDateTime;
        user.HighPart = userTime.dwHighDateTime;
        kernel.LowPart = kernelTime.dwLowDateTime;
        kernel.HighPart = kernelTime.dwHighDateTime;

        return (user.QuadPart*1e2 + kernel.QuadPart*1e2); // time in nanoseconds
    }
    return 0.0; // Fallback if GetProcessTimes fails
}

int sortingSolutionSecond(vector<int>& v1, int k, double& startCpuTime, double& endCpuTime) {
    // Get initial CPU time
    startCpuTime += GetProcessCpuTime();
    quickSortStart(v1, 0, v1.size()-1);
    int method1 = v1[k-1];
    endCpuTime += GetProcessCpuTime();
    return method1;
}
void sortingSolutionFirst(vector<int>& v1, int k) {
    int method1;
    double startCpuTime, endCpuTime;

    for (int i=1; i<100;i++) {
        vector<int> v1_copy = v1;
        method1 = sortingSolutionSecond(v1_copy, k, startCpuTime, endCpuTime);
    }

    cout << "Sorting: " << method1 << "\n";
    cout << "Time taken by sorting per iteration: " << fixed << setprecision(6) << (endCpuTime - startCpuTime)/100.0 << " nanoseconds\n\n\n";
    return;
}
int BFPRTSolutionSecond(vector<int>& v1, int k,double& startCpuTime, double& endCpuTime) {
    // Get initial CPU time
    startCpuTime += GetProcessCpuTime();
    int method2 = kthSmallest(v1, k);
    endCpuTime += GetProcessCpuTime();
    return method2;
}


void BFPRTSolutionFirst(vector<int>& v1, int k) {
    int method2;
    double startCpuTime, endCpuTime;

    for (int i=0; i<100;i++) {
        vector<int> v1_copy = v1;
        method2 = BFPRTSolutionSecond(v1_copy, k, startCpuTime, endCpuTime);
    }

    cout << "BFPRT: " << method2 << "\n";
    cout << "Time taken by BFPRT per iteration: " << fixed << setprecision(6) << (endCpuTime - startCpuTime)/100.0 << " nanoseconds\n\n\n";
    return;
}

int main () {
    vector<int> v;
    randomArray(1000000,v);
    // int ar[] = {1,10,50,100,500,1000};
    int k = 15;

    cout << "In K = "<<k << "---------------------------------------------\n\n";
    // Method 1. Sort vector v using quick sort and then return kth smallest element
    std::thread worker1([&v, k]() {
        // Increase thread priority (Windows-specific)
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

        // Execute the sorting method
        sortingSolutionFirst(v, k);
    });
    worker1.join();


    // Method 2. Use BFPRT selection algorithm to find kth smallest element
    std::thread worker2([&v, k]() {
        // Increase thread priority (Windows-specific)
        SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);

        // Execute the BFPRT method
        BFPRTSolutionFirst(v, k);
    });
    worker2.join();





    return 0;
}