#include "Weapon.h" 

#include <string>
#include <array>
#include <cstdlib>

std::string Weapon::getName() {
	return name;
}

std::array<int, 2> Weapon::getAttack() const {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	if ((std::rand() % 100 + 1) > hitRate) { // implements hit rate
		return { 0, 0 };
	} 
	else {
		return { healthAttack, energyAttack };
	}

}

