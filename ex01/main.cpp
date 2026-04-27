#include "Serializer.hpp"
#include <iostream>

int main()
{
	Data* original = new Data();
	original->value = 42;

	// pointeur → entier
	uintptr_t raw = Serializer::serialize(original);

	// entier -> pointeur
	Data* restored = Serializer::deserialize(raw);

	// les deux pointent vers le même objet
	std::cout << (original == restored) << std::endl; // 1
	std::cout << restored->value << std::endl;         // 42
}
