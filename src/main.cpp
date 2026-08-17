    #include "ring_buffer.h"
    #include <iostream>
    #include "matching_engine.h"
    #include <random>
    #include <fstream>
    #include <sstream>
    #include <string>
    #include <vector>
    #include <thread>
    void ingestion_thread_fn(RingBuffer<Order,1024> &buffer,std::string& csv_path,std::atomic<bool> &ingestion_done){
        std::ifstream file(csv_path);
        int max_orders=50000;
        int count =0;
        if(!file.is_open()) {
            std::cout << "[Ingestion] ERROR: could not open " << csv_path << "\n";
            ingestion_done.store(true);
            return;
        }

        std::string line;
        uint64_t id_counter = 1;

        while(std::getline(file,line) and count <max_orders){
            std::stringstream ss(line);
            std::string field;
            std::vector<std::string> fields;
            while( std::getline(ss,field,',') ){
                fields.push_back(field);
            }
            if(fields.size()  < 6 ) continue;

            Order o;
            o.id = id_counter++;
            o.timestamp = std::stoull(fields[4]);
            o.price = std::stod(fields[1]);
            o.qty = std::stod(fields[2])* 1000000;
            o.side = (fields[5] == "True" )? Side::SELL :  Side::BUY;
            o.type = OrderType::LIMIT;
            o.prev = nullptr;
            o.next = nullptr;

            while(!buffer.push(o)){
                std::this_thread::yield();
            }
            count++;
        }

        
        ingestion_done.store(true);
        std::cout << "[Ingestion] Done\n";
    }

    void matching_thread_fn(RingBuffer<Order,1024> &inputbuffer,RingBuffer<Fill,1024> &outputbuffer,
        std::atomic<bool> &ingestion_done,std::atomic<bool> &matching_done){
        MatchingEngine engine;
        int last_fill_count =0;
        while(true){
            Order o;
            if(inputbuffer.pop(o)){
                engine.process(o.id,o.timestamp,o.price,o.qty,o.side,o.type);
                auto& fills = engine.get_fills();
                for(int i=last_fill_count;i<fills.size();i++){
                    Fill f  =fills[i];
                    while(!outputbuffer.push(f)){
                        std::this_thread::yield();
                    }
                }
                last_fill_count = fills.size();
            }
            else if(ingestion_done.load()){
                break;
            }
            else{
                std::this_thread::yield();  
            }
            
        }
        matching_done.store(true);
        std::cout << "[Matching] Done — resting orders: "
                << engine.get_book().order_count() << "\n";

        auto& latency = engine.get_latency_log();
        if(!latency.empty()) {
            uint64_t sum = 0;
            for(auto c : latency) sum += c;

            double avg_ns = (sum / (double)latency.size()) / 5.5;
            std::cout << "[Matching] Avg cycles per order: " << avg_ns <<"ns" << "\n";
            std::cout << "[Matching] Total latency samples: " << latency.size() << "\n";
        }
    }   

    void analytics_thread_fn(RingBuffer<Fill,1024>&output,std::atomic<bool>&matching_done){
        int fill_count =0;
        double total_value=0;

        while(true){
            Fill f;
            if(output.pop(f)){
                fill_count++;
                total_value += f.price*f.qty;
                // std::cout << "[Analytics] Fill#" << fill_count
                //         << " Buy#"  << f.buy_order_id
                //         << " Sell#" << f.sell_order_id
                //         << " price=" << f.price
                //         << " qty="   << f.qty << "\n";
                
            }
            else if(matching_done.load()){
                break;

            }
            else {
                std::this_thread::yield();
            }
        }
        std::cout << "\n[Analytics] Total fills: " << fill_count << "\n";
        std::cout << "[Analytics] Avg fill value: "
                << (fill_count ? total_value / fill_count : 0) << "\n";
    }

    int main() {

        RingBuffer<Order,1024> input_buffer;
        RingBuffer<Fill,1024> output_buffer;
        std::atomic<bool> ingestion_done{false};
        std::atomic<bool> matching_done{false};
        
        std::string csv = {"/home/divya/Desktop/NexusLOB/data/BTCUSDT-trades-2024-01-01.csv"};

        std::thread ingestion(ingestion_thread_fn,std::ref(input_buffer),std::ref(csv),std::ref(ingestion_done));
        std::thread matching(matching_thread_fn,std::ref(input_buffer),std::ref(output_buffer),std::ref(ingestion_done),std::ref(matching_done));
        std::thread analytics(analytics_thread_fn,std::ref(output_buffer),std::ref(matching_done));
        ingestion.join();
        matching.join();
        analytics.join();
        
        std::cout << "\n[Main] Pipeline complete.\n";
        
        
        return 0;
    }       