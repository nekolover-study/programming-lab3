# ЛР3. Тесты и сериализация

В Ubuntu 24.04 нужны g++, cppcheck, libboost-test-dev, libgtest-dev, doctest-dev, python3, Rust с Cargo и rustup. Команды из корня репозитория.

```bash
rustup component add clippy llvm-tools-preview
bash check.sh
```

Скрипт собирает один набор C++ в конфигурациях Google Test, Boost.Test и doctest. В Rust выполняется cargo test --lib. Выходные файлы в results обновляются. Порог 85% относится к строкам библиотек. Тесты и измерительный код исключены. Открыть локально можно [Google Test](results/Google.html), [Boost.Test](results/Boost.html), [doctest](results/Doctest.html) и [Rust](results/Rust.html).

Быстрая проверка Rust без измерения покрытия — `cargo test --manifest-path rust/Cargo.toml`. Бенчмарки печатают n, время заполнения массива, заполнения стека и снятия со стека в мкс, затем контрольное число. Для C++ файлы sample.bin и sample.txt, для Rust rust.bin и sample-rust.txt. Текстовые форматы разные. Снимки следует читать соответствующей реализацией.
