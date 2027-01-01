#include "../src/zoo.h"

static_assert(is_abstract<Animal>::value, "Animal must be abstract");
static_assert(has_virtual_destructor<Animal>::value, "Animal needs a virtual destructor");
static_assert(!is_base_of<Animal, Zoo>::value, "Zoo holds animals, it is not one");

// A species that Zoo has never heard of.
int fed = 0, freed = 0;
class Cat : public Animal {
public:
    Cat() : Animal("Tom", 1) {}
    void makeSound() const override {}
    void feed() override { fed++; }
    ~Cat() { freed++; }
};

int failures = 0;
void expect(bool ok, const string& what) {
    cerr << (ok ? "ok    " : "FAIL  ") << what << endl;
    if (!ok) failures++;
}

int main() {
    ostringstream captured;
    streambuf* console = cout.rdbuf(captured.rdbuf());
    {
        Zoo zoo("Test Zoo");
        expect(zoo.count() == 0, "a new zoo is empty");
        zoo.addAnimal(new Cat());
        zoo.addAnimal(new Cat());
        expect(zoo.count() == 2, "count follows addAnimal");
        zoo.dailyRoutine();
        expect(fed == 2, "the routine feeds every animal once, new species included");
        expect(freed == 0, "animals stay alive while the zoo is open");
    }
    expect(freed == 2, "closing the zoo frees every animal once");
    cout.rdbuf(console);
    return failures ? 1 : 0;
}
