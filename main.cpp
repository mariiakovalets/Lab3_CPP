#include <iostream>
#include <thread>
#include <latch>
#include <syncstream>
#include <format>

std::latch a_done(3);
std::latch b_done(2);
std::latch c_done(3);
std::latch d_done(2);
std::latch e_done(2);
std::latch f_done(2);
std::latch g_done(1);
std::latch h_done(2);
std::latch i_done(2);

void f(char name, int number) {
    std::osyncstream(std::cout) << std::format("З набору {} виконано дію {}.\n", name, number);
}

void run(char name, int from, int to) {
    for (int i = from; i <= to; ++i) 
    f(name, i);
}

void worker1() {
    run('a', 1, 2);
    a_done.arrive_and_wait();
    
    run('c', 1, 4);
    c_done.arrive_and_wait();
    
    run('g', 1, 4);
    g_done.count_down();
    
    g_done.wait();
    h_done.wait();
    i_done.wait();
    
    run('j', 1, 2);
}

void worker2() {
    run('a', 3, 4);
    a_done.arrive_and_wait();
    
    run('c', 5, 6);
    c_done.arrive_and_wait();
    
    run('d', 1, 3);
    d_done.arrive_and_wait();
    
    e_done.wait();
    
    run('h', 1, 3);
    h_done.arrive_and_wait();
    
    g_done.wait();
    i_done.wait();
    
    run('j', 3, 5);
}

void worker3() {
    run('a', 5, 6);
    a_done.arrive_and_wait();
    
    run('c', 7, 8);
    c_done.arrive_and_wait();
    
    run('d', 4, 5);
    d_done.arrive_and_wait();
    
    e_done.wait();
    
    run('h', 4, 5);
    h_done.arrive_and_wait();
    
    g_done.wait();
    i_done.wait();
    
    run('j', 6, 8);
}

void worker4() {
    run('b', 1, 3);
    b_done.arrive_and_wait();
    
    run('e', 1, 5);
    e_done.arrive_and_wait();
    
    run('f', 1, 4);
    f_done.arrive_and_wait();
    
    run('i', 1, 2);
    i_done.arrive_and_wait();
}

void worker5() {
    run('b', 4, 5);
    b_done.arrive_and_wait();
    
    run('e', 6, 8);
    e_done.arrive_and_wait();
    
    run('f', 5, 9);
    f_done.arrive_and_wait();
    
    run('i', 3, 6);
    i_done.arrive_and_wait();
}

int main() {
    std::osyncstream(std::cout) << "Обчислення розпочато.\n";
    {
    std::jthread t1(worker1);
    std::jthread t2(worker2);
    std::jthread t3(worker3);
    std::jthread t4(worker4);
    std::jthread t5(worker5);
    }

    std::osyncstream(std::cout) << "Обчислення завершено.\n";

    return 0;
}