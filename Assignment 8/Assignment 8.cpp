// Rachel Ward
// CIS 142 K
// Assignment 8
// 11/30/26

#include <iostream>
#include <string>
#include <ctime>
#include <vector>
#include <fstream>
using namespace std;

class Animal { // parent class
private:
    string type;
    int age;
    bool sex; // true = female, false = male
public:
    Animal() {
        type = "n/a";
        sex = false;
        age = 0;
    };
    Animal(string t, bool s, int a) {
        type = t;
        sex = s;
        age = a;
    };
    string getType() { // type getter
        return type;
    };
    bool getSex() { // sex getter
        return sex;
    };
    int getAge() { // age getter
        return age;
    };
    void ageUp() { // age up function
        age++;
    };
    bool death() {
        int deathChance = rand() % 20; // generate a number between 0 and 19
        return (deathChance == 0); // if deathChance = 0 the animal dies (5% chance)
    };
        
    void displayInfo() {
        cout << "I am a " << (sex ? "female" : "male") << " " << type << " and I am " << age << " months old." << endl;
    };
};


class Mammal : public Animal {
public:
    Mammal(string t, bool s, int a) : Animal(t, s, a) {}
    bool canGiveBirth() {
        return (getSex() && getAge() % 12 == 0 && getAge() > 0); // Female mammals give birth every 12 months
    }
    Mammal giveBirth() {
        bool newSex = rand() % 2; // choose a random sex (0 or 1)
        return Mammal(getType(), newSex, 0);
    }
};

class Fish : public Animal {
public:
    Fish(string t, bool s, int a) : Animal(t, s, a) {}
    bool canGiveBirth() {
        return (getSex() && getAge() % 6 == 0 && getAge() > 0); // Female fish give birth every 6 months
        // add a parameter that there has to be at least one male
    }
    Fish giveBirth() {
        bool newSex = rand() % 2;
        return Fish(getType(), newSex, 0);
    }
};

class Bird : public Animal {
public:
    Bird(string t, bool s, int a) : Animal(t, s, a) {}
    bool canGiveBirth() {
        return (getSex() && getAge() % 9 == 0 && getAge() > 0); // Female birds give birth every 9 months
        // add a parameter that there has to be at least one male
    }
    Bird giveBirth() {
        bool newSex = rand() % 2;
        return Bird(getType(), newSex, 0);
    }
};

bool maleMammalCheck(vector<Mammal>& mammals, string type) {
    for (int i = 0; i < mammals.size(); i++) {
        if (mammals[i].getSex() == false && mammals[i].getType() == type) {
            return true;
        }
    }
    return false; // no males found
};

bool maleFishCheck(vector<Fish>& fish, string type) {
    for (int i = 0; i < fish.size(); i++) {
        if (fish[i].getSex() == false && fish[i].getType() == type) {
            return true;
        }
    }
    return false;
};

bool maleBirdCheck(vector<Bird>& birds, string type) {
    for (int i = 0; i < birds.size(); i++) {
        if (birds[i].getSex() == false && birds[i].getType() == type) {
            return true;
        }
    }
    return false;
};

void saveGame(string filename, int months, vector<Mammal>& mammals, vector<Fish>& fish, vector<Bird>& birds) {
    ofstream outfile(filename);
    if (!outfile) {
        cout << "ERROR: opening file " << filename << endl;
        return;
    }
    outfile << months << endl; // total months passed
    outfile << mammals.size() << endl; // number of mammals
    for (int i = 0; i < mammals.size(); i++) {
        outfile << mammals[i].getType() << " " << mammals[i].getSex() << " " << mammals[i].getAge() << endl; // write as 'type sex age' per line
    }
    outfile << fish.size() << endl; // number of fish
    for (int i = 0; i < fish.size(); i++) {
        outfile << fish[i].getType() << " " << fish[i].getSex() << " " << fish[i].getAge() << endl;
    }
    outfile << birds.size() << endl; // number of birds
    for (int i = 0; i < birds.size(); i++) {
        outfile << birds[i].getType() << " " << birds[i].getSex() << " " << birds[i].getAge() << endl;
    }

    outfile.close();
};

void loadGame(string filename, int& months, vector<Mammal>& mammals, vector<Fish>& fish, vector<Bird>& birds) {
    ifstream inFile(filename); // open file
    if (!inFile) {
        return; // no save file found, start new game
    }
    // make sure vectors are empty
    mammals.clear();
    fish.clear();
    birds.clear();

    inFile >> months; // number of months passed
    // name variables
    int count;
    string type;
    bool sex;
    int age;

    inFile >> count; // number of mammals
    for (int i = 0; i < count; i++) { // add mammals to vector
        inFile >> type >> sex >> age;
        mammals.push_back(Mammal(type, sex, age));
    };

    inFile >> count; // number of fish
    for (int i = 0; i < count; i++) { // add fish to vector
        inFile >> type >> sex >> age;
        fish.push_back(Fish(type, sex, age));
    };

    inFile >> count; // number of birds
    for (int i = 0; i < count; i++) { // add birds to vector
        inFile >> type >> sex >> age;
        birds.push_back(Bird(type, sex, age));
    };

    inFile.close(); // close file
};

void resetGame(int& months, vector<Mammal>& mammals, vector<Fish>& fish, vector<Bird>& birds) {
    mammals.clear();
    fish.clear();
    birds.clear();
    months = 0;
    saveGame("NoahsArkSave.txt", months, mammals, fish, birds);
};

int main() {

    srand(time(0));

    // create vectors to hold animals  
    vector<Mammal> mammals;
    vector<Fish> fish;
    vector<Bird> birds;

    int months = 0; // set start time to 0 months

    loadGame("NoahsArkSave.txt", months, mammals, fish, birds);

    // if vectors are empty, create original 12 animals and add to vectors
    if (mammals.empty() && fish.empty() && birds.empty()) {
        mammals.push_back(Mammal("cat", true, 0));
        mammals.push_back(Mammal("cat", false, 0));
        mammals.push_back(Mammal("dog", true, 0));
        mammals.push_back(Mammal("dog", false, 0));

        fish.push_back(Fish("goldfish", true, 0));
        fish.push_back(Fish("goldfish", false, 0));
        fish.push_back(Fish("tuna", true, 0));
        fish.push_back(Fish("tuna", false, 0));

        birds.push_back(Bird("hawk", true, 0));
        birds.push_back(Bird("hawk", false, 0));
        birds.push_back(Bird("pigeon", true, 0));
        birds.push_back(Bird("pigeon", false, 0));
    };

    

    bool gameOver = false; // while gameOver is false, game is still running
    int menu;

    
    while (!gameOver && months < 36) {
        int mammalCount = mammals.size();
        int fishCount = fish.size();
        int birdCount = birds.size();
        int totalAnimals = mammalCount + fishCount + birdCount;

        cout << "You have been on the ark for " << months << " months. There are " << totalAnimals << " animals on the Ark. Would you like to:" << endl;
        cout << "1 - Let another month pass" << endl;
        cout << "2 - Check inventory" << endl;
        cout << "3 - Exit" << endl;

        cin >> menu;

        switch (menu) {
        case 1: // another month passes, all animals age up by 1 month, animals give birth if possible
        {
            months++;
            for (int i = 0; i < mammalCount; i++) {
                mammals[i].ageUp();
                if (mammals[i].death()) { // if the death function returns true
                    cout << "A " << mammals[i].getType() << " has died." << endl;
                    mammals.erase(mammals.begin() + i); // the animal dies and is removed from the vector
                    i--; // decrement i to account for the removed animal
                    mammalCount--; // decrement mammalCount to account for the removed animal
                }
            }
            for (int i = 0; i < fishCount; i++) {
                fish[i].ageUp();
                if (fish[i].death()) {
                    cout << "A " << fish[i].getType() << " has died." << endl;
                    fish.erase(fish.begin() + i);
                    i--; // decrement i to account for the removed animal
                    fishCount--; // decrement fishCount to account for the removed animal
                }
            }
            for (int i = 0; i < birdCount; i++) {
                birds[i].ageUp();
                if (birds[i].death()) {
                    cout << "A " << birds[i].getType() << " has died." << endl;
                    birds.erase(birds.begin() + i);
                    i--; // decrement i to account for the removed animal
                    birdCount--; // decrement birdCount to account for the removed animal
                }
            }
            if (mammals.empty() || fish.empty() || birds.empty()) { // if any animal group is extinct, the game ends
                cout << "One or more animal groups have gone extinct. You lose." << endl;
                resetGame(months, mammals, fish, birds);
                gameOver = true;
                break;
            }
            for (int i = 0; i < mammalCount; i++) {
                if (mammals[i].canGiveBirth() && maleMammalCheck(mammals, mammals[i].getType())) { // if a mammal can give birth and there are male mammals of the same type
                    Mammal baby = mammals[i].giveBirth(); // the mammal gives birth
                    mammals.push_back(baby); // add the baby to the vector
                    cout << "A " << baby.getType() << " was born." << endl;
                }
            }
            for (int i = 0; i < fishCount; i++) {
                if (fish[i].canGiveBirth() && maleFishCheck(fish, fish[i].getType())) { // if a fish can give birth and there are male fish of the same type
                    Fish baby = fish[i].giveBirth(); // the fish gives birth
                    fish.push_back(baby); // add the baby to the vector
                    cout << "A " << baby.getType() << " was born." << endl;
                }
            }
            for (int i = 0; i < birdCount; i++) {
                if (birds[i].canGiveBirth() && maleBirdCheck(birds, birds[i].getType())) { // if a bird can give birth and there are male birds of the same type
                    Bird baby = birds[i].giveBirth(); // the bird gives birth
                    birds.push_back(baby); // add the baby to the vector
                    cout << "A " << baby.getType() << " was born." << endl;
                }
            }
            break;
        }

        case 2: // print all animals on Ark
        {
            int animalCount = 1;
            for (int i = 0; i < mammals.size(); i++) {
                cout << "Animal #" << animalCount++ << ": ";
                mammals[i].displayInfo();
            }
            for (int i = 0; i < fish.size(); i++) {
                cout << "Animal #" << animalCount++ << ": ";
                fish[i].displayInfo();
            }
            for (int i = 0; i < birds.size(); i++) {
                cout << "Animal #" << animalCount++ << ": ";
                birds[i].displayInfo();
            }
            break;
        }

        case 3: // save and close the game
            saveGame("NoahsArkSave.txt", months, mammals, fish, birds);
            gameOver = true;
            break;

        default: // error message
            cout << "Invalid option. Please try again." << endl;
            break;

        }
        
        if (months == 36 && !gameOver) {
            mammalCount = mammals.size();
            fishCount = fish.size();
            birdCount = birds.size();
            totalAnimals = mammalCount + fishCount + birdCount;

            cout << "36 months have passed. You have " << totalAnimals << " animals on the Ark." << endl;
            cout << "There are " << mammalCount << " mammals, " << fishCount << " fish, and " << birdCount << " birds." << endl;

            if (mammalCount > 0 && fishCount > 0 && birdCount > 0 && totalAnimals <= 50) {
                cout << "Congratulations! You win!" << endl;
            }
            else if (mammalCount == 0 || fishCount == 0 || birdCount == 0) {
                cout << "One or more animal groups have gone extinct. You lose." << endl;
            }
            else if (totalAnimals > 50) {
                cout << "You have too many animals on the Ark. You lose." << endl;
            }
            
            resetGame(months, mammals, fish, birds);
            gameOver = true;
        }
    }
    return 0;
}

