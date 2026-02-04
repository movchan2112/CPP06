#include "inc/Base.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>


int main(){
	std::srand(std::time(NULL));
	for (int i = 0; i < 10; i++){
		Base *p = generate();

		std::cout << "identify(ptr): ";
		identify(p);

		std::cout << "identify(ref): ";
		identify(*p);

		delete p;
		std::cout << "----" << std::endl;
	}

	std::cout << "identify(ptr): ";
	identify(NULL);

	std::cout << "identify(ref): ";
	identify(NULL);
	return 0;
}