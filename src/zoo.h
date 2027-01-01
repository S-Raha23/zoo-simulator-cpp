#pragma once
#include <bits/stdc++.h>
using namespace std;

class Animal {
private:
    string name;
    int age;

public:
    Animal(string name, int age) : name(name), age(age) {}

    string getName() const {
        return name;
    }

    virtual void makeSound() const = 0;

    virtual void feed() = 0;

    virtual void describe() const {
        cout << name << ", age " << age << endl;
    }

    virtual ~Animal() {
        cout << name << " goes home" << endl;
    }
};
class Lion : public Animal {
public:
    Lion(string name, int age) : Animal(name, age) {}

    void makeSound() const override {
        cout << getName() << ": Roar" << endl;
    }

    void feed() override {
        cout << getName() << " eats meat" << endl;
    }
};
class Elephant : public Animal {
public:
    Elephant(string name, int age) : Animal(name, age) {}

    void makeSound() const override {
        cout << getName() << ": Trumpet" << endl;
    }

    void feed() override {
        cout << getName() << " eats grass" << endl;
    }
};

class Penguin : public Animal {
public:
    Penguin(string name, int age) : Animal(name, age) {}

    void makeSound() const override {
        cout << getName() << ": Honk" << endl;
    }

    void feed() override {
        cout << getName() << " eats fish" << endl;
    }
};

class Parrot : public Animal {
private:
    int words;

public:
    Parrot(string name, int age, int words)
        : Animal(name, age), words(words) {}

    void makeSound() const override {
        cout << getName() << ": Hello" << endl;
    }

    void feed() override {
        cout << getName()
             << " eats seeds and learns a word" << endl;
        words++;
    }

    void describe() const override {
        Animal::describe();
        cout << "  knows " << words << " words" << endl;
    }

    ~Parrot() {
        cout << getName() << " flies out" << endl;
    }
};

class Zoo{
private:
    string name;
    vector<Animal*> animals;
public:
    Zoo(string name):name(name){}

    void addAnimal(Animal* a){
        animals.push_back(a);
    }
    int count() const{
        return animals.size();
    }

    void dailyRoutine(){
        cout<<"== "<<name<<" =="<<endl;
        for(Animal* a:animals){
            a->describe();
            a->makeSound();
            a->feed();
        }
    }
    ~Zoo(){
        for(Animal* a:animals){
            delete a;
        }
        cout<<name<<" closed"<<endl;
    }
};