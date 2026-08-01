#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <ctime>
#include <clocale>
using namespace std;

class Inventory;
class Item;

class Player {
private:
	string name;
	int health;
	bool isAlive;
public:
	Player(string name, int health) {
		this->health = health;
		this->name = name;
		isAlive = true;
	}
	Player() {

	}

	bool getIsAlive() {
		return isAlive;
	}
	void setIsAlive(bool isAliveO) {
		isAlive = isAliveO;
	}
	int getHealth() {
		return health;
	}
	string getNameOfPlayer() {
		return this->name;
	}
	friend void showStatus(Inventory inventory, Player player);

	void playerAttack(Player & player, Inventory & inventory, Player & enemy, Inventory inventoryM);
	void playerUseItem(Inventory inventory);
};

class Item;

class Inventory {

public:
	friend void showStatus(Inventory inventory, Player player);
	friend void Player::playerAttack(Player & player, Inventory & inventory, Player & enemy, Inventory inventoryM);
	friend void Player::playerUseItem(Inventory inventory);
	void getListOfItems() {
		for (int i = 0; i < capacityOfInventory; i++)
		{
			cout << allInventory[i] << "\t";
		}
	}
	Inventory(Player & player) : userOfInventory(player) {}

	Player & getUserOfInventory() {
		return userOfInventory;
	}
	string getActiveItem() {
		return activeItem;
	}
	int getIndexOfActiveItem() {
		return indexOfActiveItem;
	}
	void takeItemActive(int index);
	void addItemToInventory(Item item);
	
	int getPowerOfActiveItem() {
		return powerOfAllItemsInInventory[indexOfActiveItem];
	}

private:
	const int capacityOfInventory = 5;
	int itemsInInventory = 0;
	string activeItem = "Ничего";
	int indexOfActiveItem = 0;
	string* allInventory = new string[capacityOfInventory];
	int* powerOfAllItemsInInventory = new int[capacityOfInventory];
	Player& userOfInventory;
};



void Player::playerAttack(Player & player, Inventory& inventory, Player& enemy, Inventory inventoryM) {
	cout << endl << player.name << " атакует! Урон " << ((inventory.activeItem == "Ничего ")
		? "кулаками" : inventory.activeItem) << ": " <<
		inventory.powerOfAllItemsInInventory[inventory.indexOfActiveItem] << endl;
	player.health -= inventoryM.powerOfAllItemsInInventory[inventoryM.indexOfActiveItem];
	cout << "Полученый вами урон: " << inventoryM.powerOfAllItemsInInventory[inventoryM.indexOfActiveItem] << endl;
	enemy.health -= inventory.powerOfAllItemsInInventory[inventory.indexOfActiveItem];
	if (enemy.health > 0 && player.health > 0) {
		cout << "Здоровье монстра после вашей атаки: " << enemy.health << endl;
	} 
	else if (enemy.health > 0 && player.health <= 0) {
		player.setIsAlive(false);
	}
	else if (enemy.health <=0 && player.health > 0) {
		cout << "ПОБЕДА! МОНСТР ПОВЕРЖЕН!" << endl;
		enemy.setIsAlive(false);
	}
}

void Player::playerUseItem(Inventory inventory) {
	if (inventory.allInventory[inventory.indexOfActiveItem] == "Зелье лечения") {
		this->health += 50;
		cout << inventory.getUserOfInventory().name << " выпил зелье лечения! Здоровье повышено на " <<
			inventory.powerOfAllItemsInInventory[inventory.indexOfActiveItem] << " ед." << endl;
	}
	else {
		cout << "Сначала надо взять зелье в руки" << endl;
	}
}

class Item {

public:
	Item() {

	}
	Item(string name, int power, string type) {
		this->name = name;
		this->power = power;
		this->type = type;
	}

	string getNameOfItem(Item item) {
		return item.name;
	}
	int getPowerOfItem(Item item) {
		return item.power;
	}

private:
	string type;
	int power;
	string name;
	static int cout;
	friend void Inventory::addItemToInventory(Item item);
};

int Item::cout = 0;

void Inventory::takeItemActive(int index) {
	activeItem = allInventory[index];
	
	if (index < itemsInInventory || index == 0) {
		indexOfActiveItem = index;
	}
	else {
		cout << "Инвентарь не на столько большой" << endl;
	}
	
}

void Inventory::addItemToInventory(Item item) {
	if (itemsInInventory < capacityOfInventory) {
		allInventory[itemsInInventory] = item.name;
		powerOfAllItemsInInventory[itemsInInventory] = item.power;
		cout << "[+] В инвентарь добавлен предмет: " << item.getNameOfItem(item) << endl;
		if (itemsInInventory == 0) {
			takeItemActive(0);
		}

		itemsInInventory++;
	}
	else {
		cout << "Твой инвентарь полон" << endl;
	}
}

void showStatus(Inventory inventory, Player player) {
	cout << "=== СТАТУС ГЕРОЯ: " << player.name << " ===" << endl;
	cout << "Здоровье (HP): " << player.health << endl;
	cout << "В руках: " << inventory.activeItem << endl;
	cout << "--- Содержимое инвентаря ---" << endl;
	for (int i = 0; i < inventory.itemsInInventory; i++)
	{
		cout << "Слот " << i << ": " << inventory.allInventory[i] << "(Сила/Эффект: " 
			<< inventory.powerOfAllItemsInInventory[i] << ")" << endl;
	}
	cout << "=============================" << endl;

}

int main() {

	setlocale(LC_ALL, "ru_RU.UTF-8");

	string* proisch = new string[3]{"Вы нашли "};

	bool game = true;

	int action;
	int weapon;

	Player player("Дима", 100);
	player.setIsAlive(true);
	Inventory inventory(player);

	Player monster("Монстр", 150);
	monster.setIsAlive(false);
	Inventory inventoryM(monster);
	

	Item topor("Топор", 50, "attack");
	Item mec("Меч", 30, "attack");
	Item ponos("Понос", 250, "attack");
	Item hill("Зелье лечения", 50, "hill");
	Item kohti("Когти", 20, "attack");

	inventory.addItemToInventory(topor);
	inventory.addItemToInventory(mec);
	inventory.addItemToInventory(ponos);
	inventory.addItemToInventory(hill);

	inventoryM.addItemToInventory(kohti);

	cout << "Вы взяли в руки " << inventory.getActiveItem() << endl;
	showStatus(inventory, player);

	while (game) {
		cout << "Выберите что сделать персонажу " << player.getNameOfPlayer() << endl;
		cout << "Нажмите 1 чтобы использовать атаковать" << endl;
		cout << "Нажмите 2 чтобы выбрать другой предмет" << endl;
		cout << "Нажмите 3 чтобы посмотреть статус персонажа" << endl;
		cout << "Нажмите 4 чтобы использовать зелье" << endl;
		cout << "Нажмите 5 чтобы сделать шаг вперед" << endl;

		cin >> action;
		switch (action) {
		case 1:
			if (monster.getIsAlive() == true && player.getIsAlive() == true) {
				cout << "\n\n\n";
				player.playerAttack(player, inventory, monster, inventoryM);
				if (player.getIsAlive() == false) {
					cout << "ПОРАЖЕНИЕ! МОНСТР ВАС ПОБЕДИЛ" << endl;
					game = false;
				}
			}
			else  {
				cout << "\n\n\n";
				cout << "Врагов поблизости нет" << endl;
				
			}
			break;
		case 2:
			cout << "\n\n\n";
			cout << "Введите слот этого предмета: ";
			cin >> weapon;
			inventory.takeItemActive(weapon);
			cout << "Вы взяли в руки " << inventory.getActiveItem() << "\n\n\n";
			break;
		case 3:
			cout << "\n\n\n";
			showStatus(inventory, player);
			break;
		case 4:
			cout << "\n\n\n";
			player.playerUseItem(inventory);
			break;
		case 5:
			if (monster.getIsAlive() == false) {
				cout << "\n\n\n";
				cout << "На вашем пути появляеться монстр" << endl;
				cout << "Мностр: Здоровье " << monster.getHealth() << " Сила: " <<
					inventoryM.getPowerOfActiveItem() << endl;
				monster.setIsAlive(true);
			}
			else {
				cout << "Сначала нужно одолеть монстра" << endl;
				cout << "pidor" << endl;
			}
			break;
			
		}
		
	}
 
}