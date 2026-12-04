classDiagram
    %% Интерфейс стратегии (Паттерн "Стратегия")
    class FeedingStrategy {
        <<interface>>
        +getFoodType()* string
    }

    class HerbivoreFeeding {
        +getFoodType() string
    }

    class CarnivoreFeeding {
        +getFoodType() string
    }

    %% Ветеринарная карта (Композиция)
    class MedicalCard {
        +string healthStatus
        +string lastCheckupDate
        +MedicalCard(string status, string date)
        +toString() string
    }

    %% Иерархия животных
    class Animal {
        <<abstract>>
        #string name
        #int age
        #string species
        #bool isFed
        #MedicalCard medicalCard
        #shared_ptr~FeedingStrategy~ feedingStrategy
        +Animal(string n, int a, string s, MedicalCard mc)
        +virtual ~Animal()
        +setFeedingStrategy(shared_ptr~FeedingStrategy~ strategy) void
        +makeSound()* string
        +getType()* string
        +feed() void
        +printInfo() void
    }

    class Mammal {
        +Mammal(string n, int a, string s, MedicalCard mc)
        +makeSound() string
        +getType() string
    }

    class Bird {
        +Bird(string n, int a, string s, MedicalCard mc)
        +makeSound() string
        +getType() string
    }

    %% Система управления зоопарком
    class ZooSystem {
        -vector~shared_ptr~Animal~~ animals
        +addAnimal(shared_ptr~Animal~ animal, shared_ptr~FeedingStrategy~ strategy) void
        +showAllAnimals() void
        +feedAll() void
        +saveToFile() void
        +loadFromFile() void
    }

    %% Отношения наследования (is-a)
    Animal <|-- Mammal
    Animal <|-- Bird

    %% Реализация интерфейса стратегии
    FeedingStrategy <|.. HerbivoreFeeding
    FeedingStrategy <|.. CarnivoreFeeding

    %% Композиция (карта не существует без животного)
    Animal *-- MedicalCard : has

    %% Зависимость / Ассоциация (Animal использует стратегию кормления)
    Animal --> FeedingStrategy : uses

    %% Агрегация (Система хранит коллекцию животных)
    ZooSystem o-- Animal : contains
