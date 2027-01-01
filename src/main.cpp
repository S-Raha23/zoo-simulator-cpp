#include "zoo.h"

int main() {
    Zoo zoo("City Zoo");
    zoo.addAnimal(new Lion("Leo", 5));
    zoo.addAnimal(new Elephant("Ella", 12));
    zoo.addAnimal(new Parrot("Polly", 3, 10));
    zoo.addAnimal(new Penguin("Pingu", 2));
    cout << "animals: " << zoo.count() << endl;
    zoo.dailyRoutine();
    zoo.dailyRoutine();
    cout << "---" << endl;
    return 0;
}
