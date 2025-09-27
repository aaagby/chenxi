#include <iostream>
#include<fstream>
#include<string>
#include<cstdlib>
#include<ctime>
using namespace std;
struct Pet{
	string name;
	int hunger;
	int happiness;
	int cleanliness;
	int energy;
	int age;
};
void initializePet(Pet &pet);
void displayStatus(const Pet&pet);
void feedPet(Pet &pet);
void playWithPet(Pet &pet);
void cleanPet(Pet &pet);
void restPet(Pet &pet);
void saveGame(const Pet &pet);
bool loadGame(Pet &pet);
void updatePetStatus(Pet &pet);
int main(){
	Pet myPet;
	int choice;
	bool gameRunning=true;
	srand(time(0));
	cout<<"=== 欢迎来到宠物养成游戏！ ==="<<endl;
	if(loadGame(myPet)){
		cout<<"游戏加载成功！欢迎回来."<<myPet.name<<"!"<<endl;
	}
	while(gameRunning){
		cout<<"\n=== 宠物菜单 ==="<<endl;
		cout<<"1.查看宠物状态"<<endl;
		cout<<"2.喂养宠物"<<endl;
		cout<<"3.与宠物玩耍"<<endl;
		cout<<"4.让宠物休息"<<endl;
		cout<<"5.清洁宠物"<<endl;
		cout<<"6.保存游戏"<<endl;
		cout<<"7.退出游戏"<<endl;
		cout<<"请选择操作选项:";
		cin>>choice;
		switch(choice){
		case 1:
			displayStatus(myPet);
			break;
		case 2:
			feedPet(myPet);
			break;
		case 3:
			playWithPet(myPet);
			break;
		case 4:
			restPet(myPet);
			break;
		case 5:
			cleanPet(myPet);
			break;
		case 6:
			saveGame(myPet);
			break;
		case 7:
			cout<<"再见！记得回来看你的宠物!"<<endl;
			gameRunning=false;
			break;
		default:
			cout<<"无效选择，请重新输入：！"<<endl;
		}
		if (choice>=1&&choice<=5){
			updatePetStatus(myPet);
		}
	}
	return 0;
}
void initializePet(Pet &pet){
	cout<<"请为你的宠物取一个名字吧:";
	cin>>pet.name;
	pet.hunger=50;
	pet.happiness=100;
	pet.cleanliness=100;
	pet.energy=100;
	pet.age=1;
	cout<<"恭喜！你的新宠物"<<pet.name<<"诞生啦！"<<endl;
}
void displayStatus(const Pet &pet) {
	cout << "\n=== " << pet.name << " 的状态 ===" << endl;
	cout << "年龄: " << pet.age << " 天" << endl;
	cout << "饥饿度: " << pet.hunger << "/100"<<endl;;
	if (pet.hunger < 30) cout << " (饥饿!)";
	else if (pet.hunger > 80) cout << " (吃得太饱!)";
	cout << endl;
	cout << "快乐度: " << pet.happiness << "/100";
	if (pet.happiness < 30) cout << " (不开心!)";
	else if (pet.happiness > 100) cout << " (非常快乐!)";
	cout << endl;
	cout << "清洁度: " << pet.cleanliness << "/100";
	if (pet.cleanliness < 30) cout << " (需要洗澡!)";
	else if (pet.cleanliness > 90) cout << " (非常干净!)";
	cout << endl;
	cout << "精力: " << pet.energy << "/100";
	if (pet.energy < 30) cout << " (需要休息!)";
	else if (pet.energy > 80) cout << " (精力充沛!)";
	cout << endl;
	int avg = (pet.hunger + pet.happiness + pet.cleanliness + pet.energy) / 4;
	if (avg >= 80) {
		cout << pet.name << " 状态极佳!" << endl;
	} else if (avg >= 60) {
		cout << pet.name << " 状态良好!" << endl;
	} else if (avg >= 40) {
		cout << pet.name << " 状态一般，需要更多照顾!" << endl;
	} else {
		cout << pet.name << " 状态不佳，急需照顾!" << endl;
	}
}
void feedPet(Pet &pet) {
	cout << "\n你给 " << pet.name << " 喂食..." << endl;	
	int foodType;
	cout << "选择食物类型: " << endl;
	cout << "1. meat (+20 饱腹度, +5 精力)" << endl;
	cout << "2. fruit (+10 饱腹度, +3 快乐度)" << endl;
	cout << "3. vegetable (+15 饱腹度, +1 快乐度)" << endl;
	cout << "请选择: ";
	cin >> foodType;
	switch (foodType) {
	case 1:
		pet.hunger = min(100, pet.hunger + 20);
		pet.energy = max(0, pet.energy + 5);
		cout << pet.name << " 吃了肉类食物，饱腹度增加了!" << endl;
		break;
	case 2:
		pet.hunger = min(100, pet.hunger + 10);
		pet.energy = min(100, pet.happiness + 3);
		cout << pet.name << " 吃了水果食物，感觉更快乐了!" << endl;
		break;
	case 3:
		pet.hunger = min(100, pet.hunger + 15);
		pet.happiness = min(100, pet.happiness + 1);
		cout << pet.name << " 吃了蔬菜，非常健康!" << endl;
		break;
	default:
		cout << "无效选择，喂食失败!" << endl;
		return;
	}
}
void playWithPet(Pet &pet) {
	cout << "\n你和 " << pet.name << " 玩耍..." << endl;
	
	int gameType;
	cout << "选择游戏类型: " << endl;
	cout << "1. 抛接球 (-10 精力, +15 快乐度, -5 清洁度)" << endl;
	cout << "2. 捉迷藏 (-15 精力, +20 快乐度, -10 清洁度)" << endl;
	cout << "3. 安静的游戏 (-5 精力, +10 快乐度)" << endl;
	cout << "请选择: ";
	cin >> gameType;
	switch (gameType) {
	case 1:
		pet.energy = max(0, pet.energy - 10);
		pet.happiness = min(100, pet.happiness + 15);
		pet.cleanliness = max(0, pet.cleanliness - 5);
		cout << pet.name << " 玩抛接球玩得很开心!" << endl;
		break;
	case 2:
		pet.energy = max(0, pet.energy - 15);
		pet.happiness = min(100, pet.happiness + 20);
		pet.cleanliness = max(0, pet.cleanliness - 10);
		cout << pet.name << " 喜欢捉迷藏游戏!" << endl;
		break;
	case 3:
		pet.energy = max(0, pet.energy - 5);
		pet.happiness = min(100, pet.happiness + 10);
		cout << pet.name << " 享受安静的时光!" << endl;
		break;
	default:
		cout << "无效选择，玩耍失败!" << endl;
		return;
	}
}
void cleanPet(Pet &pet) {
	cout << "\n你给 " << pet.name << " 洗澡..." << endl;
	pet.cleanliness = 100;
	pet.happiness = min(100, pet.happiness + 5); 
	pet.energy = max(0, pet.energy - 5); 
	cout << pet.name << " 现在干净又清爽!" << endl;
}
void restPet(Pet &pet) {
	cout << "\n你让 " << pet.name << " 休息..." << endl;
	int restType;
	cout << "选择休息方式: " << endl;
	cout << "1. 小憩 (+20 精力, -5 饥饿度)" << endl;
	cout << "2. 深度睡眠 (+40 精力, -10 饥饿度)" << endl;
	cout << "请选择: ";
	cin >> restType;
	switch (restType) {
	case 1:
		pet.energy = min(100, pet.energy + 20);
		pet.hunger = max(0, pet.hunger - 5);
		cout << pet.name << " 小憩后精神好多了!" << endl;
		break;
	case 2:
		pet.energy = min(100, pet.energy + 40);
		pet.hunger = max(0, pet.hunger - 10);
		cout << pet.name << " 深度睡眠后精力充沛!" << endl;
		break;
	default:
		cout << "无效选择，休息失败!" << endl;
		return;
	}
}
void saveGame(const Pet &pet) {
	ofstream outFile("pet_save.txt");
	if (outFile) {
		outFile.write(reinterpret_cast<const char*>(&pet), sizeof(Pet));
		cout << "游戏已保存!" << endl;
	} else {
		cout << "保存游戏失败!" << endl;
	}
	outFile.close();
}
bool loadGame(Pet &pet) {
	ifstream inFile("pet_save.txt");
	if (inFile) {
		inFile.read(reinterpret_cast<char*>(&pet), sizeof(Pet));
		inFile.close();
		return true;
	}
	return false;
}
void updatePetStatus(Pet &pet) {
	pet.age++;
	pet.hunger = max(0, pet.hunger - (5 + rand() % 5));
	pet.energy = max(0, pet.energy - (3 + rand() % 3));
	pet.cleanliness = max(0, pet.cleanliness - (2 + rand() % 3));
	if (pet.hunger < 30 || pet.energy < 20 || pet.cleanliness < 20) {
		pet.happiness = max(0, pet.happiness - (5 + rand() % 5));
	} else {
		pet.happiness = min(100, pet.happiness + (1 + rand() % 3));
	}
	if (pet.hunger <= 0 || pet.energy <= 0 || pet.happiness <= 0) {
		cout << "\n!!! 警告 !!! " << pet.name << " 的状态极差，需要立即照顾!" << endl;
	}
}
