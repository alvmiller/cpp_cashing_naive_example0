// https://zandrofargnoli.co.uk/posts/2021/02/resource_caching/
// https://martin-ueding.de/posts/c-cache-decorator/
// https://medium.com/@tusharmalhotra_81114/creating-a-flexible-json-driven-cache-for-optimizing-c-application-performance-f369ca48ae36
// https://github.com/vpetrigo/caches

#include <functional>
#include <map>

template <typename R, typename... A>
class CacheDecorator {
  public:
    CacheDecorator(std::function<R(A...)> f) : f_(f) {}

    R operator()(A... a) {
        std::tuple<A...> key(a...);
        auto search = map_.find(key);
        if (search != map_.end()) {
            return search->second;
        }

        auto result = f_(a...);
        map_[key] = result;
        return result;
    }

  private:
    std::function<R(A...)> f_;
    std::map<std::tuple<A...>, R> map_;
};

#include <iostream>

double square(int x) {
    std::cout << "square(" << x << ")" << std::endl;
    return x * x;
}

double mult(int x, float y) {
    std::cout << "mult(" << x << ", " << y << ")" << std::endl;
    return x * y;
}

int main(int argc, char **argv) {
    CacheDecorator<double, int> cd(square);
    std::cout << cd(2) << std::endl;
    std::cout << cd(2) << std::endl;
    std::cout << cd(4) << std::endl;
    std::cout << cd(2) << std::endl;
    std::cout << cd(4) << std::endl;

    CacheDecorator<double, int, float> cd2(mult);
    std::cout << cd2(2, 1.0) << std::endl;
    std::cout << cd2(2, 1.3) << std::endl;
    std::cout << cd2(4, 1.0) << std::endl;
    std::cout << cd2(2, 1.0) << std::endl;
    std::cout << cd2(4, 1.0) << std::endl;
}
