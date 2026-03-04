# Компилятор и флаги
CXX = g++
CXXFLAGS = -Wall -std=c++17 -fPIC -I$(CIPHER_DIR)

# Каталоги
SRC_DIR := src
CIPHER_DIR := ciphers
BUILD_DIR := build
OBJ_DIR := obj

# Цель и библиотеки
TARGET := $(BUILD_DIR)/Shifr_RGR
LIBS := $(BUILD_DIR)/libsimple_replacement.so $(BUILD_DIR)/libtable_cipher.so $(BUILD_DIR)/libvernam_cipher.so

# Объектные файлы
OBJS := $(OBJ_DIR)/main.o $(OBJ_DIR)/menu.o $(OBJ_DIR)/fileio.o

# Цель по умолчанию
all: $(BUILD_DIR) $(OBJ_DIR) $(TARGET) $(LIBS)

# Сборка исполняемого файла
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ -ldl

# Сборка объектных файлов
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.cpp $(SRC_DIR)/menu.h $(SRC_DIR)/fileio.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/menu.o: $(SRC_DIR)/menu.cpp $(SRC_DIR)/menu.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/fileio.o: $(SRC_DIR)/fileio.cpp $(SRC_DIR)/fileio.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Сборка .so библиотек
$(BUILD_DIR)/libsimple_replacement.so: $(CIPHER_DIR)/simple_replacement.cpp $(CIPHER_DIR)/simple_replacement.h
	$(CXX) $(CXXFLAGS) -shared -o $@ $<

$(BUILD_DIR)/libtable_cipher.so: $(CIPHER_DIR)/table_cipher.cpp $(CIPHER_DIR)/table_cipher.h
	$(CXX) $(CXXFLAGS) -shared -o $@ $<

$(BUILD_DIR)/libvernam_cipher.so: $(CIPHER_DIR)/vernam_cipher.cpp $(CIPHER_DIR)/vernam_cipher.h
	$(CXX) $(CXXFLAGS) -shared -o $@ $<

# Создание директорий
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Очистка
clean:
	rm -rf $(OBJ_DIR) $(BUILD_DIR)
