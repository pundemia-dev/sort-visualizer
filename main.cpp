#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <optional>
#include <queue>
#include <unistd.h>
#include <string>

using namespace std;

#define MAX_NUMBER 9 //max number of array 
#define CELL_BETWEEN 1 //count of cells between numbers
#define DELAY_BETWEEN_FRAMES 150'000 //in microseconds (10^7 mcsec = 1 sec)
#define DELAY_BETWEEN_SORTS 3 //in seconds

class Sort_analys{ // TODO:only for not duplicated elements, create id to improve this
    private:
        string function_name;
        int cell_count;
        vector <int> last_arr;// TODO:remove this
        struct selection_unit{
            int x;
            int y;
        };
        struct buffer_unit{
            vector <vector <optional <int>>> matrix; 
            vector <selection_unit> selection;
        };
        queue <buffer_unit> buffer; // rendered frames
        void Print(){
            /* Printing rendered frames */
            NewFrame();
            while(buffer.size() > 1){
                system("clear");
                printf("%s\n", function_name.c_str());
                buffer_unit local_buffer_unit = buffer.front();
                
                for(int j = 0;j < local_buffer_unit.matrix.size();++j){//134567289 
                    for(int k = 0;k < local_buffer_unit.matrix[j].size();++k){
                        if(local_buffer_unit.matrix[j][k].has_value()){
                            bool no_selection_flag = true;
                            if(local_buffer_unit.selection.size() != 0)
                                for(const auto &unit: local_buffer_unit.selection)
                                    if(unit.x == k && unit.y == j){
                                        printf("\033[31m%-*d\033[0m", cell_count, *local_buffer_unit.matrix[j][k]);
                                        no_selection_flag = false;
                                        break;
                                    }
                            if(no_selection_flag) printf("%-*d", cell_count, *local_buffer_unit.matrix[j][k]);
                        }
                        else
                            printf("%-*s", cell_count, "");
                    }
                    printf("\n");
                }
                buffer.pop();
                usleep(DELAY_BETWEEN_FRAMES);
            }
        }
        void Move(int last_x, int last_y, int new_x, int new_y){
            /* Create frame: moving on character from begin pos to end pos */
            swap(buffer.back().matrix[last_y][last_x], buffer.back().matrix[new_y][new_x]);
            buffer.back().selection.push_back({new_x, new_y});
        }
        void NewFrame(){
            /* Create frame: creating new frame - duplicate last frame */
            buffer.push({buffer.back().matrix, vector <selection_unit> {}});
        }
        void Insert(int a, int b){
            /* Create frame: all frames for insert animation */
            Move(a, 1, a, 1);
            NewFrame();

            Move(a, 1, a, 0);
            NewFrame();

            for(int i = a;i != b;i = i + ((b - a)/abs(b - a))){
                Move(i, 0, i+(b-a)/abs(b-a), 0);
                Move(i, 1, i+(b-a)/abs(b-a), 1);//stels_move
                NewFrame();
            }

            Move(b, 0, b, 1);
            //NewFrame();
            Print();
        }
        void Swap(int a, int b){
            /* Create frame; all frames for swap animation */
            Move(a, 1, a, 1);
            Move(b, 1, b, 1);
            NewFrame();

            Move(a, 1, a, 0);
            Move(b, 1, b, 2);
            NewFrame();            
            for(int i = a, j = b;i < b;++i, --j){//23456 .
                Move(i, 0, i+1, 0);
                Move(j, 2, j-1, 2);
                NewFrame();
            }
            
            Move(b, 0, b, 1);
            Move(a, 2, a, 1);
            //NewFrame();
            Print();
        }
    public:
        Sort_analys(const vector <int> &arr, const string &fn, const int &cc) : last_arr(arr), function_name(fn), cell_count(cc){
            vector <vector <optional <int>>> temp1;
            vector <optional <int>> temp2(arr.size());
            temp1.push_back(temp2);
            for(int i = 0;i < arr.size();++i)
                temp2[i] = arr[i];
            temp1.push_back(temp2);
            fill(temp2.begin(), temp2.end(), nullopt);
            temp1.push_back(temp2);
            buffer.push({temp1, vector <selection_unit> {}});
            Print();
        }
        void compare(int a, int b){
            /* Compare: create single frame and display it */
            system("clear");
            printf("%s\n\n", function_name.c_str());
            for(const auto &unit: last_arr){
                if(unit == a)
                    printf("\033[31m%-*d\033[0m", cell_count, unit);
                else if(unit == b)
                    printf("\033[33m%-*d\033[0m", cell_count, unit);
                else
                    printf("%-*d", cell_count, unit);
            }
            printf("\n");
            usleep(DELAY_BETWEEN_FRAMES * 4);
        }
        void destination(int a, int b){
            /* Destination: create single frame and display it */
            system("clear");
            printf("%s\n\n", function_name.c_str());
            for(const auto &unit: last_arr){
                if(unit == a)
                    printf("\033[31m%-*d\033[0m", cell_count, unit);
                else if(unit == b)
                    printf("\033[32m%-*d\033[0m", cell_count, unit);
                else
                    printf("%-*d", cell_count, unit);
            }
            printf("\n");
            usleep(DELAY_BETWEEN_FRAMES * 7);
        }
        void render(const vector <int> &arr){
            /* Analysis of what has changed with array - insert or swap
             * in case of insert - the start and end positions of the character
             * in case of swap - first unit of swap and second 
             * calling follow function */
            //insert 123456 swap 123456
            //       134562      163452
            optional <int> a;
            optional <int> b;
            bool insert_flag = false;
            for(int i = 0;i < arr.size();++i){
                if(!a){
                    if(last_arr[i] != arr[i])
                        a = i;
                }else if(last_arr[i] != arr[i]){
                    if(b)
                        insert_flag = true;
                    b = i;
                }}
            if(a){
                if(insert_flag){
                    if(last_arr[*b] == arr[*a])
                        swap(a, b);
                    Insert(*a, *b);   
                }else Swap(*a, *b);
            }
            last_arr= arr;
        }
};

void bubble_sort(vector <int>& arr, Sort_analys& sa){
    /* Bubble sort */
    for(int i = 0; i < arr.size() - 1; ++i)
        for(int j = 0; j < arr.size() - i - 1;++j){
            sa.compare(arr[j], arr[j + 1]);    
            if(arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]), sa.destination(arr[j + 1], arr[j]), sa.render(arr);
        }
}

void insertion_sort(vector <int>& arr, Sort_analys& sa) {
    /* Insertion sort */
    for (size_t i = 1; i < arr.size(); ++i) {
    int x = arr[i];
    size_t j = i;
    while (j > 0 && arr[j - 1] > x) {
        arr[j] = arr[j - 1];
        sa.compare(x, arr[j - 1]);
        --j;
    }
    sa.destination(x, arr[j]);
    arr[j] = x;
    sa.render(arr);
  }
}

int partition(vector<int>& values, int l, int r, Sort_analys& sa) {
    int x = values[r];
    int less = l;

    for (int i = l; i < r; ++i) {
        sa.compare(9999, x);
        if (values[i] <= x) {
            sa.destination(values[i], values[less]);
            swap(values[i], values[less]);
            sa.render(values);
            ++less;
        }
    }
    sa.compare(values[less], values[r]);
    sa.destination(values[less], values[r]);
    swap(values[less], values[r]);
    sa.render(values);
    return less;
}

void quick_sort_impl(vector<int>& values, int l, int r, Sort_analys& sa) {
    if (l < r) {
        int q = partition(values, l, r, sa);
        quick_sort_impl(values, l, q - 1, sa);
        quick_sort_impl(values, q + 1, r, sa);
    }
}

void quick_sort(vector <int> &arr, Sort_analys& sa){
    /* Quick sort: main call */
    quick_sort_impl(arr, 0, arr.size() - 1, sa);
}

typedef void (*func) (vector <int>&, Sort_analys&);

int main(){
    /* Creating list of sorts functions for easy iterationk */
    func sort_functions[3];
    sort_functions[0] = bubble_sort;
    sort_functions[1] = insertion_sort;
    sort_functions[2] = quick_sort;
    string function_names[3];
    function_names[0] = "Bubble sort";
    function_names[1] = "Insertion sort";
    function_names[2] = "Quick sort";
    vector <int> arr;
    /* Creating array */
    for(int i = 1;i <= MAX_NUMBER;++i)
        arr.push_back(i);
    default_random_engine gen; // TODO: make changing seed to generator, using time
    for(int i = 0;i < 3;++i){
        shuffle(arr.begin(), arr.end(), gen); // shuffle array
        /* Creating object of class, that display sort */
        Sort_analys sa(arr, function_names[i], to_string(MAX_NUMBER).size() + CELL_BETWEEN);
        sort_functions[i](arr, sa); // calling function
        sleep(DELAY_BETWEEN_SORTS);
    }
}

