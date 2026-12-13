# Random numbers in C++

C++ provides random-number engines and distributions in the `<random>` header. Prefer this library over `rand()`/`srand()`: it separates the source of randomness from the probability distribution and gives you much better control.

## 1. Create and seed a random-number engine

An engine maintains internal state and produces a sequence of pseudo-random numbers. Create it once (for example, in `main` or as a long-lived object) and pass it to the functions that need randomness.

```cpp
#include <random>

int main() {
    std::random_device rd;
    std::mt19937 gen(rd()); // Mersenne Twister, 32-bit result type

    // Reuse gen for subsequent random operations.
}
```

- `std::mt19937` is a deterministic pseudo-random engine. Given the same seed, it produces the same sequence.
- `std::random_device` is commonly used to obtain a seed, but the C++ standard does not guarantee that it is backed by a nondeterministic source on every implementation.
- Do not reseed the engine before every draw or in every function. Reusing the engine preserves its evolving state and avoids repeatedly restarting the sequence.
- The period of `std::mt19937` is \(2^{19937}-1\). This is the length of its output cycle, **not** the number of possible seeds.

For a seed with more input entropy, you can initialize the engine through `std::seed_seq`:

```cpp
std::random_device rd;
std::seed_seq seed{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
std::mt19937 gen(seed);
```

For reproducible tests or simulations, use a fixed seed instead:

```cpp
std::mt19937 gen(12345);
```

## 2. Choose a distribution

A distribution maps the engine's output to a probability distribution. Construct it with the parameters you need, then call it with the engine.

### 2.1. Uniform integer distribution

Both endpoints are included: \([a, b]\).

```cpp
std::uniform_int_distribution<int> dist(a, b);
int x = dist(gen);
```

### 2.2. Uniform real-number distribution

The lower endpoint is included and the upper endpoint is excluded: \([a, b)\). The default interval is \([0.0, 1.0)\).

```cpp
std::uniform_real_distribution<double> dist(0.0, 1.0);
double x = dist(gen);
```

### 2.3. Normal distribution

The parameters are the mean (\(\mu\)) and standard deviation (\(\sigma\)); the standard deviation must be greater than zero.

```cpp
std::normal_distribution<double> dist(0.0, 1.0);
double x = dist(gen);
```

### 2.4. Bernoulli distribution

Produces `true` with probability `p` and `false` with probability \(1-p\).

```cpp
std::bernoulli_distribution dist(0.7); // 70% chance of true
bool result = dist(gen);
```

## 3. Examples

The snippets below assume that `gen` is an already-initialized `std::mt19937` engine.

### 3.1. Shuffle a collection

```cpp
#include <algorithm>
#include <random>
#include <vector>

std::vector<int> cards{1, 2, 3, 4, 5};
std::shuffle(cards.begin(), cards.end(), gen);
```

### 3.2. Select a random element from a vector

Check that the vector is not empty before constructing the distribution; otherwise the range would be invalid.

```cpp
#include <random>
#include <stdexcept>
#include <vector>

template <typename T>
const T& randomChoice(const std::vector<T>& values, std::mt19937& gen) {
    if (values.empty()) {
        throw std::invalid_argument("randomChoice requires a non-empty vector");
    }

    std::uniform_int_distribution<std::size_t> dist(0, values.size() - 1);
    return values[dist(gen)];
}
```

The returned reference refers to an element in the original vector. Do not keep it after that element is erased or the vector is destroyed.

### 3.3. Generate a random alphanumeric string

```cpp
#include <random>
#include <string>

std::string randomString(std::size_t len, std::mt19937& gen) {
    static constexpr char charset[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    std::uniform_int_distribution<std::size_t> dist(0, sizeof(charset) - 2);
    std::string result(len, ' ');

    for (char& ch : result) {
        ch = charset[dist(gen)];
    }

    return result;
}
```

`sizeof(charset) - 2` is the index of the last character before the terminating null character.

### 3.4. Weighted random selection (for example, game loot)

`std::discrete_distribution` treats the supplied values as relative weights. They do not have to add up to 100.

```cpp
#include <random>

std::discrete_distribution<int> drop{60, 30, 10};
int item = drop(gen);

// item == 0: Normal      (60 / 100)
// item == 1: Rare        (30 / 100)
// item == 2: Legendary   (10 / 100)
```

## 4. Notes and pitfalls

- **Keep the engine alive and reuse it.** Pass it by reference when helper functions need to draw from the same sequence.
- **Distributions are not engines.** A distribution describes how values should be sampled; the engine supplies the underlying pseudo-random sequence.
- **Do not use these examples for security-sensitive tokens or passwords.** The standard random engines, including `std::mt19937`, are not cryptographically secure. Use an operating-system cryptographic random source or a suitable cryptographic library for that purpose.
