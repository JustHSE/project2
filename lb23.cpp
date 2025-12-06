#include <iostream>
#include <iomanip>

using namespace std;

int inputCount()
{
    int n;
    cout << "=== Анализ сенсора ===" << endl;
    cout << "Введите количество измерений: ";
    cin >> n;
    return n;
}

void inputData(float* p, int n)
{
    cout << "Введите значения: ";
    for (int i = 0; i < n; i++)
    {
        cin >> *(p + i); 
    }
}

float average(const float* p, int n)
{
    float sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += *(p + i);  
    }
    return sum / n;
}

float minValue(const float* p, int n)
{
    float min = *p;  
    for (int i = 1; i < n; i++)
    {
        if (*(p + i) < min)  
        {
            min = *(p + i);  
        }
    }
    return min;
}

float maxValue(const float* p, int n)
{
    float max = *p;  
    for (int i = 1; i < n; i++)
    {
        if (*(p + i) > max)  
        {
            max = *(p + i);  
        }
    }
    return max;
}

float* filterAboveAverage(float* p, int n, int& newCount)  
{
    float avg = average(p, n);
    int count = 0;
    
    for (int i = 0; i < n; i++)
    {
        if (*(p + i) > avg)  
        {
            count++;
        }
    }
    
    if (count == 0)
    {
        newCount = 0;
        return nullptr;
    }
    
    float* newArray = new float[count];
    int index = 0;
    
    for (int i = 0; i < n; i++)
    {
        if (*(p + i) > avg)  
        {
            *(newArray + index) = *(p + i);  
            index++;
        }
    }
    
    newCount = count;
    return newArray;
}

int main()
{
    #ifdef _WIN32
    system("chcp 65001 > nul");
    #endif
    
    int n = inputCount();
    float* p = new float[n];
    
    inputData(p, n);
    
    float avg = average(p, n);
    float min = minValue(p, n);
    float max = maxValue(p, n);
    
    int filteredCount = 0;
    float* filtered = filterAboveAverage(p, n, filteredCount);
    
    cout << "\n";
    cout << "Среднее значение: " << setprecision(1) << avg << endl;
    cout << "Минимум: " << min << endl;
    cout << "Максимум: " << max << endl;
    cout << "\n";
    cout << "Значения выше среднего:" << endl;
    
    if (filteredCount > 0)
    {
        for (int i = 0; i < filteredCount; i++)
        {
            cout << setprecision(1) << *(filtered + i);  
            if (i < filteredCount - 1)
            {
                cout << " ";
            }
        }
        cout << "\n";
    }
    else
    {
        cout << "Нет значений выше среднего.\n";
    }
    
    delete[] p;
    delete[] filtered;
    
    return 0;
}