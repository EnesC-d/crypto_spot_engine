#include<iostream>
#include<thread>

struct Work {
    int& counter;

    void operator()() const {
        for (int i = 0; i < 1000000; i += 1) {
            counter += 1;
        }
    }
};

int main(){
    int counter = 0;
    Work work{counter};
    std::thread t1(work);
    std::thread t2(work);

    t1.join();
    t2.join();
    std::cout << counter << "\n";
    return 0;

}