#include "inc/Serializer.hpp"
#include <iostream>

int main(){
	Data data;
	data.id = 42;
	data.name = "hello";

	//put this in uintptr_t raw = Serializer::serialize(&data);
	Data data2;
	data.id = 4;
	data.name = "h";

	uintptr_t raw = Serializer::serialize(&data);
	Data *ptr = Serializer::deserialize(raw);

	std::cout << "Original ptr: " << &data << std::endl;
	std::cout << "Deserialized ptr: " << ptr << std::endl;

	if(ptr == &data)
		std::cout << "All good" << std::endl;
	else
		std::cout << "Failed" << std::endl;
	return 0;
}