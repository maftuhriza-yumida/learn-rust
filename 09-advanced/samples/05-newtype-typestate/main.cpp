#include <iostream>
#include <string>

struct TaskId { unsigned long long value; };
struct Title { std::string value; };
struct New {};
struct Valid {};
struct TaskValid;

struct TaskNew {
    TaskId id;
    Title title;

    static bool create(unsigned long long id, const std::string& raw, TaskNew& out, std::string& error) {
        std::string trimmed = raw;
        trimmed.erase(0, trimmed.find_first_not_of(" \t\r\n"));
        trimmed.erase(trimmed.find_last_not_of(" \t\r\n") + 1);
        if (trimmed.empty()) { error = "judul tidak boleh kosong"; return false; }
        if (trimmed.size() > 100) { error = "judul terlalu panjang"; return false; }
        out = TaskNew{TaskId{id}, Title{trimmed}};
        return true;
    }

    TaskValid validate() const;
};

struct TaskValid {
    TaskId id;
    Title title;
    bool done;

    TaskValid complete() { TaskValid next = *this; next.done = true; return next; }
    std::string show() const {
        return std::string(done ? "[x]" : "[ ]") + " " + std::to_string(id.value) + " " + title.value;
    }
};

TaskValid TaskNew::validate() const { return TaskValid{id, title, false}; }

int main() {
    TaskNew task;
    std::string error;
    if (!TaskNew::create(1, " belajar rust ", task, error)) {
        std::cout << "error: " << error << "\n";
        return 0;
    }
    TaskValid valid = task.validate();
    std::cout << valid.show() << "\n";
    TaskValid done = valid.complete();
    std::cout << done.show() << "\n";

    TaskNew bad;
    if (!TaskNew::create(2, "   ", bad, error)) std::cout << "error: " << error << "\n";
    return 0;
}
