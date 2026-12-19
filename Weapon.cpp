#include "Weapon.h" 

#include <string>
#include <array>
#include <cstdlib>

std::string Weapon::getName() const{
	return name;
}

int Weapon::getAttack() const {
	if ((std::rand() % 100 + 1) > hitRate) { // implements hit rate
		return 0;
	}
	else {
		return attack;
	}

}
