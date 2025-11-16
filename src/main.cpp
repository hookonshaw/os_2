#include <iostream>
#include <vector>
#include <cmath>
#include <random>
#include <limits>
#include <pthread.h>

struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {

    }
};

struct Cluster {
    Point centroid;
    std::vector<Point> points;
    
    Cluster(double x = 0, double y = 0) : centroid(x, y) {

    }
};

struct ThreadData {
    int thread_id;
    int start;
    int end;
    const std::vector<Point>& points;
    const std::vector<Cluster>& clusters;
    std::vector<int>& assignments;
    
    ThreadData(int id, int s, int e, const std::vector<Point>& pts, const std::vector<Cluster>& cls, std::vector<int>& assign)
        : thread_id(id), start(s), end(e), points(pts), clusters(cls), assignments(assign) {}
};

double distance(const Point& a, const Point& b) {
    return std::sqrt(std::pow(a.x - b.x, 2) + std::pow(a.y - b.y, 2));
}

void* assign_points_thread(void* arg) {
    ThreadData* data = static_cast<ThreadData*>(arg);
    
    for (int i = data->start; i <= data->end; i++) {
        double min_dist = std::numeric_limits<double>::max();
        int best_cluster = 0;
        
        for (size_t j = 0; j < data->clusters.size(); j++) {
            double dist = distance(data->points[i], data->clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                best_cluster = j;
            }
        }
        
        data->assignments[i] = best_cluster;
    }
    
    pthread_exit(nullptr);
}

std::vector<Cluster> initialize_clusters(const std::vector<Point>& points, int k) {
    std::vector<Cluster> clusters(k);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, points.size() - 1);
    
    for (int i = 0; i < k; i++) {
        int random_index = dist(gen);
        clusters[i].centroid = points[random_index];
    }
    
    return clusters;
}

std::vector<Cluster> kmeans(const std::vector<Point>& points, int k, int max_iterations = 100, int num_threads = 1) {
    if (points.empty() || k <= 0) return {};
    
    std::vector<Cluster> clusters = initialize_clusters(points, k);
    std::vector<int> assignments(points.size(), 0);
    bool changed = true;
    int iterations = 0;
    
    while (changed && iterations < max_iterations) {
        changed = false;
        
        if (num_threads > 1 && points.size() > 100) {
            std::vector<pthread_t> threads(num_threads);
            std::vector<ThreadData*> thread_data(num_threads);
            
            int points_per_thread = points.size() / num_threads;
            int remaining_points = points.size() % num_threads;
            int current_point = 0;
            
            for (int i = 0; i < num_threads; i++) {
                int extra = (i < remaining_points) ? 1 : 0;
                int end_point = current_point + points_per_thread + extra - 1;
                
                thread_data[i] = new ThreadData(i, current_point, end_point, points, clusters, assignments);
                pthread_create(&threads[i], nullptr, assign_points_thread, thread_data[i]);
                
                current_point = end_point + 1;
            }
            
            for (int i = 0; i < num_threads; i++) {
                pthread_join(threads[i], nullptr);
                delete thread_data[i];
            }
        } else {
            for (size_t i = 0; i < points.size(); i++) {
                double min_dist = std::numeric_limits<double>::max();
                int best_cluster = 0;
                
                for (size_t j = 0; j < clusters.size(); j++) {
                    double dist = distance(points[i], clusters[j].centroid);
                    if (dist < min_dist) {
                        min_dist = dist;
                        best_cluster = j;
                    }
                }
                
                if (assignments[i] != best_cluster) {
                    assignments[i] = best_cluster;
                    changed = true;
                }
            }
        }
        
        std::vector<Cluster> new_clusters(k);
        std::vector<int> cluster_sizes(k, 0);
        
        for (size_t i = 0; i < points.size(); i++) {
            int cluster_id = assignments[i];
            new_clusters[cluster_id].centroid.x += points[i].x;
            new_clusters[cluster_id].centroid.y += points[i].y;
            cluster_sizes[cluster_id]++;
        }
        
        for (int i = 0; i < k; i++) {
            if (cluster_sizes[i] > 0) {
                new_clusters[i].centroid.x /= cluster_sizes[i];
                new_clusters[i].centroid.y /= cluster_sizes[i];
            } else {
                new_clusters[i].centroid = clusters[i].centroid;
            }
        }
        
        clusters = new_clusters;
        iterations++;
    }

    for (size_t i = 0; i < points.size(); i++) {
        clusters[assignments[i]].points.push_back(points[i]);
    }
    
    std::cout << "Кластеризация завершена за " << iterations << " итераций." << std::endl;
    return clusters;
}

std::vector<Point> generate_random_points(int count) {
    std::vector<Point> points;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dist(0.0, 100.0);
    
    for (int i = 0; i < count; i++) {
        points.emplace_back(dist(gen), dist(gen));
    }
    
    return points;
}

int main() {
    std::vector<Point> points;
    int choice;
    
    std::cout << "Выберите способ ввода данных:" << std::endl;
    std::cout << "1. Ввести точки вручную" << std::endl;
    std::cout << "2. Сгенерировать случайные точки" << std::endl;
    std::cin >> choice;
    
    if (choice == 1) {
        int n;
        std::cout << "Введите количество точек: ";
        std::cin >> n;
        
        std::cout << "Введите координаты точек (x y):" << std::endl;
        for (int i = 0; i < n; i++) {
            double x, y;
            std::cin >> x >> y;
            points.emplace_back(x, y);
        }
    } else {
        int n;
        std::cout << "Введите количество точек для генерации: ";
        std::cin >> n;
        points = generate_random_points(n);
    }
    
    int k;
    std::cout << "Введите количество кластеров: ";
    std::cin >> k;
    
    int num_threads;
    std::cout << "Введите количество потоков: ";
    std::cin >> num_threads;
    
    if (k <= 0 || points.size() < static_cast<size_t>(k)) {
        std::cerr << "Ошибка: недопустимое количество кластеров!" << std::endl;
        return 1;
    }
    
    std::vector<Cluster> clusters = kmeans(points, k, 100, num_threads);
    
    std::cout << "\nРезультаты кластеризации:" << std::endl;
    for (size_t i = 0; i < clusters.size(); i++) {
        std::cout << "Кластер " << i + 1 << ":" << std::endl;
        std::cout << "  Центроид: (" << clusters[i].centroid.x << ", " << clusters[i].centroid.y << ")" << std::endl;
        std::cout << "  Количество точек: " << clusters[i].points.size() << std::endl;
        
        int points_to_show = std::min(5, static_cast<int>(clusters[i].points.size()));
        if (points_to_show > 0) {
            std::cout << "  Первые " << points_to_show << " точек: ";
            for (int j = 0; j < points_to_show; j++) {
                std::cout << "(" << clusters[i].points[j].x << "," << clusters[i].points[j].y << ") ";
            }
            if (clusters[i].points.size() > static_cast<size_t>(points_to_show)) {
                std::cout << "...";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
    
    return 0;
}