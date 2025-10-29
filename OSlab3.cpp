#include <windows.h>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
struct ThreadData {
    int threadId;
    int arraySize;
    int* array;
    CRITICAL_SECTION* cs;
    HANDLE startEvent;
    HANDLE continueEvent;
    HANDLE stopEvent;
    HANDLE cannotContinueEvent;
};
// Функция потока marker
DWORD WINAPI markerThread(LPVOID param) {
    ThreadData* data = (ThreadData*)param;
    int threadId = data->threadId;
    int* array = data->array;
    int arraySize = data->arraySize;
    WaitForSingleObject(data->startEvent, INFINITE);
    srand(threadId);
    int markedCount = 0;
    bool working = true;
    while (working) {
        while (true) {
            int index = rand() % arraySize;
            EnterCriticalSection(data->cs);
            if (array[index] == 0) {
                Sleep(5);
                array[index] = threadId;
                Sleep(5);
                markedCount++;
                LeaveCriticalSection(data->cs);
            }
            else {
                LeaveCriticalSection(data->cs);
                break;
            }
        }
    }
}
int main() {
    setlocale(LC_ALL, "Russian");
    int arraySize;
    int threadCount;
    cout << "Введите размер массива: ";
    cin >> arraySize;
    cout << "Введите количество потоков marker: ";
    cin >> threadCount;
}