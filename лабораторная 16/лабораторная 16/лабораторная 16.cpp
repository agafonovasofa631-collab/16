#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
using namespace std;

// 1. ПАТТЕРН СТРАТЕГИЯ (Кормление)
class FeedingStrategy {
public:
    virtual ~FeedingStrategy() = default;
    virtual string getFoodType() const = 0;
};

class HerbivoreFeeding : public FeedingStrategy {
public:
    string getFoodType() const override { return "Трава, сено, овощи"; }
};

class CarnivoreFeeding : public FeedingStrategy {
public:
    string getFoodType() const override { return "Мясо, рыба"; }
};

// 2. ВЕТЕРИНАРНАЯ КАРТА (Композиция)
class MedicalCard {
public:
    string healthStatus;
    string lastCheckupDate;

    MedicalCard(string status = "Здоров", string date = "Не проводился")
        : healthStatus(status), lastCheckupDate(date) {
    }

    string toString() const {
        return healthStatus + ";" + lastCheckupDate;
    }
};

// 3. ИЕРАРХИЯ ЖИВОТНЫХ (Наследование)
class Animal {
protected:
    string name;
    int age;
    string species;
    bool isFed;
    MedicalCard medicalCard;
    shared_ptr<FeedingStrategy> feedingStrategy; // Указатель на стратегию

public:
    Animal(string n, int a, string s, MedicalCard mc)
        : name(n), age(a), species(s), isFed(false), medicalCard(mc) {
    }

    virtual ~Animal() = default;

    // Сеттер для смены стратегии кормления (паттерн Стратегия)
    void setFeedingStrategy(shared_ptr<FeedingStrategy> strategy) {
        feedingStrategy = strategy;
    }

    // Полиморфный метод (у каждого вида свой звук)
    virtual string makeSound() const = 0;

    // Общий метод кормления
    void feed() {
        if (!feedingStrategy) {
            cout << name << " не имеет стратегии кормления!" << endl;
            return;
        }
        if (isFed) {
            cout << name << " уже сыт." << endl;
            return;
        }
        isFed = true;
        cout << "Кормим " << name << ". Еда: " << feedingStrategy->getFoodType() << endl;
    }

    // Геттеры для сериализации
    string getName() const { return name; }
    int getAge() const { return age; }
    string getSpecies() const { return species; }
    bool getFedStatus() const { return isFed; }
    MedicalCard getMedicalCard() const { return medicalCard; }

    virtual string getType() const = 0; // Тип для сохранения (Mammal/Bird)

    virtual void printInfo() const {
        cout << "[" << getType() << "] " << name << " (" << species << "), Возраст: " << age
            << ", Здоровье: " << medicalCard.healthStatus
            << ", Сыт: " << (isFed ? "Да" : "Нет")
            << ". Звук: " << makeSound() << endl;
    }
};

class Mammal : public Animal {
public:
    Mammal(string n, int a, string s, MedicalCard mc) : Animal(n, a, s, mc) {}
    string makeSound() const override { return "Рык/Мяуканье"; }
    string getType() const override { return "Mammal"; }
};

class Bird : public Animal {
public:
    Bird(string n, int a, string s, MedicalCard mc) : Animal(n, a, s, mc) {}
    string makeSound() const override { return "Чириканье/Карканье"; }
    string getType() const override { return "Bird"; }
};

// 4. СИСТЕМА УПРАВЛЕНИЯ ЗООПАРКОМ
class ZooSystem {
private:
    vector<shared_ptr<Animal>> animals;
    const string filename = "zoo_data.txt";

public:
    void addAnimal(shared_ptr<Animal> animal, shared_ptr<FeedingStrategy> strategy) {
        animal->setFeedingStrategy(strategy);
        animals.push_back(animal);
    }

    void showAllAnimals() const {
        if (animals.empty()) {
            cout << "В зоопарке нет животных." << endl;
            return;
        }
        cout << "\n Список животных " << endl;
        for (const auto& animal : animals) {
            animal->printInfo();
        }
    }

    void feedAll() {
        cout << "\n Кормление " << endl;
        for (auto& animal : animals) {
            animal->feed();
        }
    }

    // СЕРИАЛИЗАЦИЯ 
    void saveToFile() const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Ошибка открытия файла для записи!" << endl;
            return;
        }

        for (const auto& animal : animals) {
            // Формат: Type;Name;Age;Species;isFed;Health;Date
            file << animal->getType() << ";"
                << animal->getName() << ";"
                << animal->getAge() << ";"
                << animal->getSpecies() << ";"
                << animal->getFedStatus() << ";"
                << animal->getMedicalCard().toString() << "\n";
        }
        file.close();
        cout << "Данные успешно сохранены в " << filename << endl;
    }

    void loadFromFile() {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Файл не найден, начинаем с пустого зоопарка." << endl;
            return;
        }

        animals.clear();
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string type, name, species, health, date;
            int age;
            bool isFed;

            getline(ss, type, ';');
            getline(ss, name, ';');
            ss >> age; ss.ignore();
            getline(ss, species, ';');
            ss >> isFed; ss.ignore();
            getline(ss, health, ';');
            getline(ss, date);

            MedicalCard mc(health, date);
            shared_ptr<Animal> animal = nullptr;

            if (type == "Mammal") {
                animal = make_shared<Mammal>(name, age, species, mc);
                animal->setFeedingStrategy(make_shared<CarnivoreFeeding>()); // Для простоты
            }
            else if (type == "Bird") {
                animal = make_shared<Bird>(name, age, species, mc);
                animal->setFeedingStrategy(make_shared<HerbivoreFeeding>()); // Для простоты
            }

            if (animal) animals.push_back(animal);
        }
        file.close();
        cout << "Данные успешно загружены." << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    ZooSystem zoo;

    // Пытаемся загрузить данные при старте
    zoo.loadFromFile();

    int choice;
    do {
        cout << "\n СИСТЕМА УПРАВЛЕНИЯ ЗООПАРКОМ " << endl;
        cout << "1. Показать всех животных" << endl;
        cout << "2. Покормить всех" << endl;
        cout << "3. Добавить стандартное животное (Тест)" << endl;
        cout << "4. Сохранить в файл" << endl;
        cout << "5. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1:
            zoo.showAllAnimals();
            break;
        case 2:
            zoo.feedAll();
            break;
        case 3:
        {
            string name, species;
            int age, type;
            cout << "Введите имя: "; cin >> name;
            cout << "Введите вид: "; cin >> species;
            cout << "Введите возраст: "; cin >> age;
            cout << "Тип (1 - Млекопитающее, 2 - Птица): "; cin >> type;

            MedicalCard mc("Здоров", "2023-10-01");
            shared_ptr<Animal> newAnimal;

            if (type == 1) {
                newAnimal = make_shared<Mammal>(name, age, species, mc);
                zoo.addAnimal(newAnimal, make_shared<CarnivoreFeeding>());
            }
            else {
                newAnimal = make_shared<Bird>(name, age, species, mc);
                zoo.addAnimal(newAnimal, make_shared<HerbivoreFeeding>());
            }
            cout << "Животное добавлено!" << endl;
        }
        break;
        case 4:
            zoo.saveToFile();
            break;
        case 5:
            zoo.loadFromFile();
            break;
        case 0:
            cout << "Выход..." << endl;
            break;
        default:
            cout << "Неверный ввод!" << endl;
        }
    } while (choice != 0);

    return 0;
}