// I applied all mental models of Rust like disciplined wise in C++20.

#include <iostream>
#include <memory>
#include <variant>
#include <optional>
#include <mutex>
#include <vector>
#include <thread>
#include <cassert>
#include <functional>

//////////////////////////////////////////////////////////////
// 1 Ownership & RAII
//////////////////////////////////////////////////////////////
template<typename T>
class Owner {
    std::unique_ptr<T> ptr;
public:
    explicit Owner(T* raw) : ptr(raw) {}
    Owner(Owner&&) noexcept = default;
    Owner& operator=(Owner&&) noexcept = default;
    Owner(const Owner&) = delete;
    Owner& operator=(const Owner&) = delete;

    T& get() { return *ptr; }
    T* operator->() { return ptr.get(); }
};

//////////////////////////////////////////////////////////////
// 2 Borrowing Helpers
//////////////////////////////////////////////////////////////
template<typename T>
class SharedRef {
    const T* ptr;
public:
    explicit SharedRef(const T& t) : ptr(&t) {}
    const T& get() const { return *ptr; }
};

template<typename T>
class MutRef {
    T* ptr;
public:
    explicit MutRef(T& t) : ptr(&t) {}
    T& get() { return *ptr; }
};

//////////////////////////////////////////////////////////////
// 3 Mutability Wrapper
//////////////////////////////////////////////////////////////
template<typename T>
class Mut {
    T value;
public:
    explicit Mut(T val) : value(val) {}
    T& get() { return value; }
    const T& get() const { return value; }
};

//////////////////////////////////////////////////////////////
// 4 Result<T,E> Error Handling
//////////////////////////////////////////////////////////////
template<typename T, typename E>
class Result {
    std::variant<T, E> storage;
public:
    Result(T value) : storage(value) {}
    Result(E error) : storage(error) {}

    bool is_ok() const { return std::holds_alternative<T>(storage); }
    bool is_err() const { return std::holds_alternative<E>(storage); }

    T unwrap() const {
        if (!is_ok()) throw std::runtime_error("unwrap on Err");
        return std::get<T>(storage);
    }

    E unwrap_err() const {
        if (!is_err()) throw std::runtime_error("unwrap_err on Ok");
        return std::get<E>(storage);
    }
};

//////////////////////////////////////////////////////////////
// 5 Checked Enum / Pattern Matching
//////////////////////////////////////////////////////////////
template<class... Ts> struct Overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> Overloaded(Ts...) -> Overloaded<Ts...>;

//////////////////////////////////////////////////////////////
// 6 Scoped Unsafe Block
//////////////////////////////////////////////////////////////
inline void unsafe_block(std::function<void()> fn) {
    fn(); // marker for unsafe operations
}

//////////////////////////////////////////////////////////////
// 7 Example Structures
//////////////////////////////////////////////////////////////
struct Particle {
    float x, y, z;
    float velocity;
};

//////////////////////////////////////////////////////////////
// 8 Example Functions
//////////////////////////////////////////////////////////////
Result<int, std::string> safe_divide(int a, int b) {
    if (b == 0) return std::string("Division by zero");
    return a / b;
}

//////////////////////////////////////////////////////////////
// 9 Main Program
//////////////////////////////////////////////////////////////
int main() {
    // Ownership & RAII
    Owner<Particle> p(new Particle{1,2,3,0.5f});
    std::cout << "Particle velocity: " << p->velocity << "\n";

    // Mutability & Borrowing
    Mut<int> value(10);
    MutRef<int> mut_ref(value.get());
    SharedRef<int> shared_ref(value.get());

    mut_ref.get() += 5;
    std::cout << "Value after mutation: " << shared_ref.get() << "\n";

    // Result / Error Handling
    auto result = safe_divide(10, 2);
    if(result.is_ok()) std::cout << "Division: " << result.unwrap() << "\n";
    else std::cout << "Error: " << result.unwrap_err() << "\n";

    // Scoped Unsafe
    int arr[2] = {10, 20};
    unsafe_block([&](){
        for(int i=0;i<2;i++) arr[i]*=2;
    });
    std::cout << "Unsafe array: " << arr[0] << ", " << arr[1] << "\n";

    // Checked Enum / Pattern Matching
    std::variant<int,float,std::string> val = 42;
    std::visit(Overloaded{
        [](int v){ std::cout << "Enum value: " << v << "\n"; },
        [](float v){ std::cout << "Enum value: " << v << "\n"; },
        [](const std::string& v){ std::cout << "Enum value: " << v << "\n"; }
    }, val);

    // Data-Oriented Design
    std::vector<Particle> particles;
    particles.push_back({0,0,0,1.0f});
    particles.push_back({1,1,1,2.0f});

    // Concurrency example (thread-safe increment)
    std::mutex mtx;
    int counter = 0;
    auto increment = [&](){
        std::lock_guard<std::mutex> lock(mtx);
        counter++;
    };
    std::thread t1(increment), t2(increment);
    t1.join(); t2.join();
    std::cout << "Counter: " << counter << "\n";

    return 0;
}

// This will help me to build my Rust intuituition to build world class softwares.
