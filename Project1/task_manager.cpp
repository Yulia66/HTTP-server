#include <iostream>
#include <future>
#include <queue>
#include <map>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include "task_manager.hpp"


    

    size_t TaskManager::submit_task(std::vector<std::string> command){ //производитель 
        std::lock_guard<std::mutex> lock(store_mtx);
        int task_id = id++;
        Task task;
        task._id = task_id;
        task._status = "pending";
        task._command = command;
        _task_store[task_id] = task;


        auto task_function = [this, task_id, command]() {
            {
            std::lock_guard<std::mutex> lock(store_mtx);
            _task_store[task_id]._status = "running";
            }   
           
            std::this_thread::sleep_for(std::chrono::seconds(5)); // Ждем 2 секунды
            {
            std::lock_guard<std::mutex> lock(store_mtx);
            _task_store[task_id]._status = "completed";
            }
            
            std::cout << "Завершение потока\\n";
        };

        _task_queue.push(task_function);
        cv.notify_one();
        return task_id;
    }


    std::string TaskManager::get_status(const int & id){
        Task task = _task_store[id];
        return task._status;

    }

    void TaskManager::worker_loop(){//потребитель
        while (true)
        {
            std::function<void()> task;
            {
                
            std::unique_lock <std::mutex> lock(mtx); 
            cv.wait(lock, [this] { return !_task_queue.empty() || stop; });
            if(stop && _task_queue.empty()) {
                break;
            }
           
            task = _task_queue.front();
            _task_queue.pop();
        }
            task();
            
        }

    }
    TaskManager::TaskManager(size_t N){
        for(int i =0; i< N; i++){
            _workers.emplace_back([this]{worker_loop();});
        }
    }



  TaskManager::~TaskManager(){
    stop = true;
    cv.notify_all();
    for(auto& worker:_workers){
        if(worker.joinable()) {
            worker.join();  // ← ЖДЕМ ПОХОРОН
        }
    }
 }