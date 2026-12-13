add_executable(hello hello.cpp)
add_executable(calculator calculator.cpp)
add_executable(guess guess.cpp)

target_compile_options(hello PRIVATE -Wall -Wextra)
target_compile_options(calculator PRIVATE -Wall -Wextra)
target_compile_options(guess PRIVATE -Wall -Wextra)
