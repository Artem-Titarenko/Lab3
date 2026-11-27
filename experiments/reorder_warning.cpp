// Тимчасовий експеримент: поля ініціалізуються за оголошенням.
// Цей файл не входить до фінальних цілей CMake.
class ReorderProbe {
public:
    ReorderProbe() : second_(2), first_(1) {}
private:
    int first_;
    int second_;
};

int main() {
    ReorderProbe probe;
}
