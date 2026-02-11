#include <vector>
#include <iostream>

int main() {

	std::vector<int> prime {2, 3, 5, 7};
	std::vector vowel {'a', 'e', 'i', 'o', 'u'};

	for (int i = 0; i < 4; i++){
		std::cout << prime[i] << " ";
	}
	std::cout << std::endl ;
	for (int i = 0; i < 5; i++){
		std::cout << vowel[i] << " ";
	}
	std::cout << std::endl;
	std::cout << "first element of prime vector " << prime[0] << std::endl;
	std::cout << "last element of prime vector " << prime[3] << std::endl;

	std::cout << "first element of vowel vector " << vowel[0] << std::endl;
	std::cout << "first element of vowel vector " << vowel[4] << std::endl;

	std::cout << "An int has " << sizeof(int) << " bytes" <<std::endl;
	std::cout << &prime[0] << std::endl;
	std::cout << &prime[1] << std::endl;
	std::cout << &prime[2] << std::endl;
	std::cout << &prime[3] << std::endl;
	// std::cout << "-------" << prime.at(10) << std::endl;

	std::vector<int> data(10);
	for (int i = 0; i < 10; i++){
		std::cout << data[i] << " ";
	}

// 	std::vector<int> arr(3);
// 	std::cout << "enter 3 integer : ";
// 	for (int i = 0; i < 3; i++){
// 		std::cin >> arr[i];
// 	}
// 	int sum = 0;
// 	for (int i = 0; i < 3; i++){
// 		 sum += arr[i]; 
// 	}
// 	std::cout << "sum of array is " << sum << std::endl;
// 	sum = 1;
// 	for (int i = 0; i < 3; i++){
// 		 sum *= arr[i]; 
// 	}
// 	std::cout << "multyp of array is " << sum << std::endl;
}