# Calculator

[Português](README.pt-BR.md)

Terminal calculator in C++. You type the whole expression and it respects precedence and parentheses.

```
> (2 + 3) * 4
= 20
> ans / 8
= 2.5
> 1 / 0
Error: division by zero
```

It has `+ - * / % ^`, history, the last result in `ans`, and works in English and Portuguese (type `lang`).

## How to run

You need CMake and a C++ compiler (on Windows, Visual Studio with C++).

```
git clone https://github.com/lukasscruzz/advanced-calculator.git
cd advanced-calculator
cmake -B build
cmake --build build --config Release
```

Windows: `.\build\Release\calculator.exe`
Linux: `./build/calculator`

Tested only on Windows.

## Tests

```
ctest --test-dir build -C Release --output-on-failure
```

## How it works

`calculator.cpp` reads the expression with one function per level of precedence. `main.cpp` is the terminal part and `lang.h` has the texts in both languages.

It does not have functions like `sqrt` or `sin` yet.

Lucas Freitas da Cruz
