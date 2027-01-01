# Zoo Simulator

A console simulation of a zoo's daily routine, written in C++17. Every species has its own sound, food and behaviour, and a new species can be added without changing the `Zoo` class.

## Features

- Four species: lion, elephant, penguin and parrot
- A daily routine that introduces, listens to and feeds every animal
- Animals can change over time: the parrot learns a new word each time it is fed
- The zoo owns its animals and frees all of them when it closes

## Build and run

Needs `g++` with C++17 support and `make`.

```bash
git clone https://github.com/S-Raha23/zoo-simulator-cpp.git
cd zoo-simulator-cpp
make run
```

## Sample output

Shortened: the full run has four animals and two days.

```
== City Zoo ==
Leo, age 5
Leo: Roar
Leo eats meat
Polly, age 3
  knows 10 words
Polly: Hello
Polly eats seeds and learns a word
---
Leo goes home
Polly flies out
Polly goes home
City Zoo closed
```

## Design

```mermaid
classDiagram
    class Animal {
        <<abstract>>
        -string name
        -int age
        +getName() string
        +makeSound()*
        +feed()*
        +describe()
    }
    class Parrot {
        -int words
        +describe()
    }
    class Zoo {
        -string name
        -vector~Animal*~ animals
        +addAnimal(Animal*)
        +count() int
        +dailyRoutine()
    }
    Animal <|-- Lion
    Animal <|-- Elephant
    Animal <|-- Penguin
    Animal <|-- Parrot
    Zoo *-- Animal : owns
```

- **`Animal`** is an abstract class. Each species must provide `makeSound()` and `feed()`, and may extend `describe()`.
- **`Zoo`** works only with `Animal` pointers, so it never checks which species it is handling.
- **Ownership:** animals passed to `addAnimal()` must be created with `new`. The zoo deletes them in its destructor, so a `Zoo` object should not be copied.

### Adding a species

```cpp
class Owl : public Animal {
public:
    Owl(string name, int age) : Animal(name, age) {}
    void makeSound() const override { cout << getName() << ": Hoot" << endl; }
    void feed() override { cout << getName() << " eats mice" << endl; }
};

zoo.addAnimal(new Owl("Olive", 4));
```

## Tests

```bash
make test
```

This runs the unit tests with AddressSanitizer turned on to catch memory errors, then compares a full run with `tests/expected_output.txt`.

## Project structure

```
src/zoo.h       Animal, the four species and Zoo
src/main.cpp    a sample zoo running for two days
tests/          unit tests and the expected output
```
