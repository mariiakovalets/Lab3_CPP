#include <iostream>
#include <format>
#include <latch>
#include <syncstream>
#include <thread>

std::latch latch_a(3);
std::latch latch_b(2);
std::latch latch_c(3);
std::latch latch_d(2);
std::latch latch_e(2);
std::latch latch_f(2);
std::latch latch_g(1);
std::latch latch_h(2);
std::latch latch_i(2);

void f(char set_name, int action_num) {
    std::osyncstream(std::cout) << std::format("З набору {} виконано дію {}.\n", set_name, action_num);
}

void run(char set, int start, int end) {
    for (int idx = start; idx <= end; ++idx) {
        f(set, idx);
    }
}

void thread_func_1() {
    run('a', 1, 2);
    latch_a.arrive_and_wait();
    
    run('c', 1, 4);
    latch_c.arrive_and_wait();
    
    run('g', 1, 4);
    latch_g.count_down();
    latch_g.wait();
    latch_h.wait();
    latch_i.wait();
    
    run('j', 1, 2);
}

void thread_func_2() {
    run('a', 3, 4);
    latch_a.arrive_and_wait();
    
    run('c', 5, 6);
    latch_c.arrive_and_wait();
    
    run('d', 1, 3);
    latch_d.arrive_and_wait();
    latch_e.wait();
    
    run('h', 1, 3);
    latch_h.arrive_and_wait();
    latch_g.wait();
    latch_i.wait();
    
    run('j', 3, 5);
}

void thread_func_3() {
    run('a', 5, 6);
    latch_a.arrive_and_wait();
    
    run('c', 7, 8);
    latch_c.arrive_and_wait();
    
    run('d', 4, 5);
    latch_d.arrive_and_wait();
    latch_e.wait();
    
    run('h', 4, 5);
    latch_h.arrive_and_wait();
    latch_g.wait();
    latch_i.wait();
    
    run('j', 6, 8);
}

void thread_func_4() {
    run('b', 1, 3);
    latch_b.arrive_and_wait();
    
    run('e', 1, 5);
    latch_e.arrive_and_wait();
    
    run('f', 1, 4);
    latch_f.arrive_and_wait();
    
    run('i', 1, 2);
    latch_i.arrive_and_wait();
}

void thread_func_5() {
    run('b', 4, 5);
    latch_b.arrive_and_wait();
    
    run('e', 6, 8);
    latch_e.arrive_and_wait();
    
    run('f', 5, 9);
    latch_f.arrive_and_wait();
    
    run('i', 3, 6);
    latch_i.arrive_and_wait();
}

int main() {
    std::osyncstream(std::cout) << "Обчислення розпочато.\n";
    {
    std::jthread thread1(thread_func_1);
    std::jthread thread2(thread_func_2);
    std::jthread thread3(thread_func_3);
    std::jthread thread4(thread_func_4);
    std::jthread thread5(thread_func_5);
    }

    std::osyncstream(std::cout) << "Обчислення завершено.\n";
    return 0;
}