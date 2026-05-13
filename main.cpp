#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>
#include <chrono>
#include <memory>
#include <iomanip>

using namespace std;


long long NUM_INCREMENTS = 1000000;

void dummy_work(int iterations) {
    volatile int k = 0; 
    for (int i = 0; i < iterations; ++i) {
        k += i * 2; 
    }
}
/* ABSTRACT COUNTER CLASS */
class Counter{
    private:
    bool true_flag = true;
    public:
    virtual void increase () = 0;
    virtual long long get_cnt () = 0;
    virtual void reset () = 0;
    virtual string get_name () = 0;
    void set_false () { true_flag = false; }
    void set_true () { true_flag = true; }
    bool is_true () { return true_flag; }
    virtual ~Counter () {};
};
/* END ABSTRACT COUNTER CLASS */

/* FULL RELAX COUNTER*/
class Relax_cnt : public Counter{
    private:
    long long cnt = 0;
    public:
    void increase(){
        ++cnt;
    }
    long long get_cnt(){ return cnt;}
    void reset(){ cnt = 0;}
    string get_name(){ return "RELAX COUNTER"; }
};
/* END FULL RELAX COUNTER */

/* MUTEX COUNTER */
class Mutex_cnt : public Counter{
    private:
    long long cnt = 0;
    mutex mtx;
    public:
    void increase(){
        mtx.lock();
        ++cnt;
        mtx.unlock();
    }
    long long get_cnt(){ return cnt;}
    void reset(){ cnt = 0;}
    string get_name(){ return "MUTEX COUNTER"; }
};
/* END MUTEX COUNTER */

/* CAS COUNTER */
class CAS_cnt : public Counter{
    private:
    atomic<long long> cnt {0};
    public:
    void increase(){
        long long old_cnt = cnt.load();
        while(!cnt.compare_exchange_weak(old_cnt, old_cnt + 1));
    }
    long long get_cnt(){ return cnt.load();}
    void reset(){ cnt.store(0);}
    string get_name(){ return "CAS COUNTER"; }
};
/* END CAS COUNTER */

/* BACK_OFF CAS COUNTER */
class Backoff_CAS_cnt : public Counter{
    private:
    atomic<long long> cnt {0};
    public:
    void increase(){
        long long old_cnt = cnt.load();
        int backoff = 1;
        while(!cnt.compare_exchange_weak(old_cnt, old_cnt + 1)){
            this_thread::sleep_for(chrono::nanoseconds(backoff));
            if(backoff < 1024) backoff *= 2;
        }
    }
    long long get_cnt(){ return cnt.load();}
    void reset(){ cnt.store(0);}
    string get_name(){ return "BACKOFF CAS COUNTER"; }
};
/* END BACK_OFF CAS COUNTER */

/*FAA COUNTER*/
class FAA_cnt : public Counter{
    private:
    atomic<long long> cnt {0};
    public:
    void increase(){
        cnt.fetch_add(1);
    }
    long long get_cnt(){ return cnt.load();}
    void reset(){ cnt.store(0);}
    string get_name(){ return "FAA COUNTER"; }
};
/* END FAA COUNTER */

void run_test(Counter &counter, int num_threads , chrono::duration<double> &duration){
    vector<thread> threads;
    counter.reset();
    long long avg_inc = NUM_INCREMENTS / num_threads;
    long long remaining = NUM_INCREMENTS % num_threads;
    auto start = chrono::high_resolution_clock::now();
    for(int i = 0; i < num_threads - 1; ++i){
        threads.emplace_back([&counter, avg_inc](){
            for(long long j = 0; j < avg_inc; ++j){
                counter.increase();
            }
        });

    }
    threads.emplace_back([&counter, avg_inc, remaining](){
        for(long long j = 0; j < avg_inc + remaining; ++j){
            counter.increase();
        }
    });
    for(auto &t : threads){
        t.join();
    }
    auto end = chrono::high_resolution_clock::now();
    duration = end - start;
    if(counter.get_cnt() != NUM_INCREMENTS){
        counter.set_false();
    }
}
void benchmark_csv(Counter &counter, int max_threads, int iteration = 1){
    cout << "Benchmarking " << counter.get_name() << ":\n";
    cout << setw(15) << "Threads" << setw(25) << "Time (seconds)\n";
    for(int num_threads = 1; num_threads <= max_threads; ++num_threads){
        chrono::duration<double> duration;
        run_test(counter, num_threads, duration);
        double time_sec = duration.count();
        cout << iteration << "," 
             << counter.get_name() << "," 
             << num_threads << "," 
             << fixed << setprecision(6) << duration.count() << ","
             << (counter.is_true() ? "CORRECT" : "INCORRECT") << "\n";
    }

}
int main(){
    const int MAX_THREADS = 100;
    int ITERS = 10;

    Relax_cnt relax_counter;
    Mutex_cnt mutex_counter;
    CAS_cnt cas_counter;
    Backoff_CAS_cnt backoff_cas_counter;
    FAA_cnt faa_counter;

    cout << "Iteration,Counter,Threads,Time,Status\n";

    for(int i = 1; i <= ITERS; ++i){
        benchmark_csv(relax_counter, MAX_THREADS, i);
        benchmark_csv(mutex_counter, MAX_THREADS, i);
        benchmark_csv(cas_counter, MAX_THREADS, i);
        benchmark_csv(backoff_cas_counter, MAX_THREADS, i);
        benchmark_csv(faa_counter, MAX_THREADS, i);
    }
    return 0;
}



