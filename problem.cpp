#include <iostream>
#include <cmath>
#include <string>
#include <cstring>
using namespace std;
// функция проверки корректности ввода целого числа
bool UserInputInt(string input) {
    if (input.empty()) return false;
    try {
        size_t pos;
        stoi(input, &pos);
        return pos == input.length();
     } 
    catch (...) {
        return false;
    }
}

bool UserInputDouble(string input) {
    if (input.empty()) return false;
    try {
        size_t pos;
        stod(input, &pos);
        return pos == input.length();
    } 
    catch (...) {
        return false;
    }
}
// функция ввода (для целых чисел)
int EnterInt(string label) {
    string raw_input;
    cout << label;
    getline(cin, raw_input);
    while (!UserInputInt(raw_input)) {
        cout << "Error! " << label;
        getline(cin, raw_input);
    }
    return stoi(raw_input);
}
// функция ввода (для вещественных чисел)
double EnterDouble(string label) {
    string raw_input;
    cout << label;
    getline(cin, raw_input);
    while (!UserInputDouble(raw_input)) {
        cout << "Error! " << label;
        getline(cin, raw_input);
    }
    return stod(raw_input);
}
void task1(){
    const int r=4;
    const int c=5;
    int matrix[r][c]={
        {1, 4, 7, 28, 0}, {3, 6, 11, 8, 15}, {5, 21, 14, 3, 16}, {0, 1, 2, 7, 19}
    };
    int result[r];
    int i=0;
    for ( auto &row: matrix) {
        double sum=0;
        for (double elem: row){
            sum+=elem;
        }
        double avg=sum/c;
        int count=0;
        for (double elem: row) {
            if (elem>avg) {
                count++;
            }
        }
        result[i++]=count;
    }
    cout <<"Результат: ";
    for (double elem: result) {
        cout << elem << " ";
    }
    cout << endl;
}
void task2(){
    int r=EnterInt("Введите кол-во строк: ");
    int c=EnterInt("Введите кол-во столбцов: ");
    int** matrix= new int*[r];
    int i=0;
    while (i<r){
        matrix[i]=new int[c];
        i++;
    }
    i=0;
    while (i<r){
        int j=0;
        while (j<c){
            *(*(matrix+i)+j)=EnterInt("Введите значения: ");
            j++;
        }
        i++;
    }
    int maxproduct=0;
    int maxcol=0;
    int j=0;
    while (j<c){
        int product=1;
        int i2=0;
        while (i2<r){
            int val=*(*(matrix+i2)+j);
            if (val==0){
                product=0;
                break;
            }
            product*=val;
            i2++;
        }
        if (j==0 || product>maxproduct){
            maxproduct=product;
            maxcol=j;
        }
        j++;
    }
    cout << "Номер столбца: " << maxcol << endl;
    cout << "Произведение: " << maxproduct << endl;
    i=0;
    while (i<r){
        delete[] matrix[i];
        i++;
    }
delete[] matrix;
}
void task3(){
    const int days=10;
    const int reg=5; 
    int matrix[days][reg];
    srand(time(0));
    for (int i=0; i<days; i++){
        for (int j=0; j<reg; j++){
            matrix[i][j]=rand()% 171+50;
        }
    }
    cout << "Матрица потребления энергии:\n ";
     for (int i=0; i<days; i++){
        for (int j=0; j<reg; j++){
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
    int porog= EnterInt("\nВведите порог перегрузок: ");
    bool found=false;
     for (int i=0; i<days; i++){
        for (int j=0; j<reg; j++){
            if (matrix[i][j]>porog){
                cout << "(" << i << "," << j << ") =" 
                << matrix[i][j]<< endl;
                found=true;
            }
        }
    }
    if (!found){
        cout << "Перегрузок не найдено. " << endl;
    }
}
int main() {   
setlocale(LC_ALL, "Russian");
int funcSelect = 0;
string input;
for (;;) {
       cout << "\n1. Задание 1." << endl;
        cout << "2. Задание 2." << endl;
        cout << "3. Задание 3." << endl;
        cout << "Нажмите 0 для выхода" << endl;
        cout << "Введите номер задания ";
        getline(cin, input);
        while (!UserInputInt(input)) {
            cout << "Ошибка! Введите номер задания (0-3): ";
            getline(cin, input);
        }
        funcSelect = stoi(input);
        
        switch (funcSelect) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 0: 
                cout << "Конец. " << endl;
                return 0;
            default:
                cout << "Неправильный номер. Введите от 0 до 3" << endl;
        }
    }
    return 0;
}