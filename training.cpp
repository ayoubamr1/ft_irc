#include <vector>
#include <iostream>

// int main() {

// 	std::vector<int> prime {2, 3, 5, 7};
// 	std::vector vowel {'a', 'e', 'i', 'o', 'u'};

// 	for (int i = 0; i < 4; i++){
// 		std::cout << prime[i] << " ";
// 	}
// 	std::cout << std::endl ;
// 	for (int i = 0; i < 5; i++){
// 		std::cout << vowel[i] << " ";
// 	}
// 	std::cout << std::endl;
// 	std::cout << "first element of prime vector " << prime[0] << std::endl;
// 	std::cout << "last element of prime vector " << prime[3] << std::endl;

// 	std::cout << "first element of vowel vector " << vowel[0] << std::endl;
// 	std::cout << "first element of vowel vector " << vowel[4] << std::endl;

// 	std::cout << "An int has " << sizeof(int) << " bytes" <<std::endl;
// 	std::cout << &prime[0] << std::endl;
// 	std::cout << &prime[1] << std::endl;
// 	std::cout << &prime[2] << std::endl;
// 	std::cout << &prime[3] << std::endl;
// 	// std::cout << "-------" << prime.at(10) << std::endl;

// 	std::vector<int> data(10);
// 	for (int i = 0; i < 10; i++){
// 		std::cout << data[i] << " ";
// 	}

// // 	std::vector<int> arr(3);
// // 	std::cout << "enter 3 integer : ";
// // 	for (int i = 0; i < 3; i++){
// // 		std::cin >> arr[i];
// // 	}
// // 	int sum = 0;
// // 	for (int i = 0; i < 3; i++){
// // 		 sum += arr[i]; 
// // 	}
// // 	std::cout << "sum of array is " << sum << std::endl;
// // 	sum = 1;
// // 	for (int i = 0; i < 3; i++){
// // 		 sum *= arr[i]; 
// // 	}
// // 	std::cout << "multyp of array is " << sum << std::endl;
// }


//=============================================================//

// template <typename T>

// void     printElement(const std::vector<T>& array, int index){
// 	if (index < 0 || index >= array.size())
// 		std::cout << "invalid index\n";
// 	else
// 		std::cout << "the value in the index " << array[index] << std::endl;
// }
// int main()
// {
//     std::vector v1 { 0, 1, 2, 3, 4 };
//     printElement(v1, 2);
//     printElement(v1, 5);

//     std::vector v2 { 1.1, 2.2, 3.3 };
//     printElement(v2, 0);
//     printElement(v2, -1);

//     return 0;
// }

//=============================================================

// move sementics

// #include <iostream>
// #include <vector>

// std::vector<int> generate() // return by value
// {
//     // We're intentionally using a named object here so mandatory copy elision doesn't apply
//     std::vector<int> arr1 { 1, 2, 3, 4, 5 }; // copies { 1, 2, 3, 4, 5 } into arr1
//     return arr1;
// }

// int main()
// {
//     std::vector<int> arr2 { generate() }; // the return value of generate() dies at the end of the expression

//     // There is no way to use the return value of generate() here
//     arr2[0] = 7; // we only have access to arr2

//     std::cout << arr2[0] << '\n';
//     std::cout << arr2[4] << '\n';

//     return 0;
// }

//=============================================================//
// #include "limits"

// template <typename T>
// T calcuteaverage(const std::vector<T> arr){

//     size_t lenght = arr.size();
//     T average = 0;
//     for (size_t index = 0; index < lenght; index++){
//         average += arr[index];
//     }
//     // std::cout << "the average is " << average << '\n';
//     average /= lenght;
//     return (average);
// }

// int getValidnumber(){
//     int num;
//     while (num < 1 || num > 9)
//     {
//         std::cout << "enter number between 1 and 9 : ";
//         std::cin >> num;
//         if (!std::cin)
//             std::cin.clear();
//         std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
//     }
//     return (num);
// }
// template <typename T>
// int    Findindex(const std::vector<T>& arr, int val){
//     for (size_t index = 0; index < arr.size(); index++){
//         if (arr[index] == val)
//             return (index);
//     }
//     return -1;
// }

// int main (){

//     // std::vector<int> testscore {84, 92, 76, 81, 56};
//     std::vector arr{ 4, 6, 7, 3, 8, 2, 1, 9 };

//     int num = getValidnumber();

//     int index = Findindex(arr, num);
//     if (index != -1)
//         std::cout << "The number " << num << " has index " << index << '\n';
//     else
//         std::cout << "The number " << num << " was not found\n";
//     // std::vector<double> testscore1 { 93.2, 88.6, 64.2, 81.0 };
    
//     // std::cout << "the average score is " << calcuteaverage(testscore) << '\n';
//     // std::cout << "the average score is " << calcuteaverage(testscore1) << '\n';
// }

//============================================================//
#include "set"
int main() {

    std::set<int> s1 {5,6,4,4,8,9};


    // Print the set using a for loop
    for (std::set<int>::iterator it = s1.begin(); it != s1.end(); it++) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
} 