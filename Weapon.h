#include <string>
#include <array>

class Weapon { // abstract class
private:
	//all of these are the base stats; they can be changed by emotion multipliers
	std::string name;
	int attack = 0;
	int hitRate = 0; // 0 to 100, 0 = no chance to hit, 100 = always hits
public:
	Weapon() : name("None"), attack(0), hitRate(0) {}
	Weapon(std::string n, int a, int hR) :
		name(n), attack(a), hitRate(hR) {
	}
	virtual std::string getName() const;
	virtual int getAttack() const; 
};

/* all values for derived weapons are predetermined

class esraWeapon : public Weapon {
public:
	esraWeapon("esraWeapon", 100, 100, 100) : Weapon("esraWeapon", 100, 100, 100) {}
};

class arthurWeapon : public Weapon {
public:
	arthurWeapon("arthurWeapon", 100, 100, 100) : Weapon("arthurWeapon", 100, 100, 100) {}
};

class meaghanWeapon : public Weapon {
public:
	meaghanWeapon("meaghanWeapon", 100, 100, 100) : Weapon("meaghanWeapon", 100, 100, 100) {}
};

class tonyWeapon : public Weapon {
public:
	tonyWeapon("tonyWeapon", 100, 100, 100) : Weapon("tonyWeapon", 100, 100, 100) {}
};

*/