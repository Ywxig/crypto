CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -Iinclude -I. -Imlkem_native -Imldsa_native \
         -DMLK_CONFIG_PARAMETER_SET=768 -DMLK_CONFIG_NO_RANDOMIZED_API \
         -DMLD_CONFIG_PARAMETER_SET=44 -DMLD_CONFIG_NO_RANDOMIZED_API
CXXFLAGS = -Wall -Wextra -Iinclude -I. -Imlkem_native -Imldsa_native

TARGET = dist/crypto

# Две раздельные статические библиотеки:
# 1. libcrypto.a для алгоритмов шифрования из src/
# 2. libmath.a для математических функций из lib/
LIB_CRYPTO = dist/libcrypto.a
LIB_MATH = dist/libmath.a

# Динамическая (разделяемая) библиотека
SHARED_LIB = dist/libcrypto.so
SHARED_SONAME = libcrypto.so
PIC_DIR = build/pic

# Исходные файлы
ALGO_SRCS = src/CSR.c src/CSK.c src/VGN.c src/DFH.c src/DFH_xor.c src/idea.c src/gost.c src/kuznyechik.c src/avalanche.c src/RC2.c src/DFHC.c

# Лабораторная работа 4 (постквантовая криптография).
# Исходники перенесены из отдельного проекта lab4 без изменений.
LAB4_SRCS = src/lab4.c src/x25519.c src/lms.c \
            mlkem_native/mlkem_native.c \
            mldsa_native/mldsa_native.c \
            src/sha2_256.c src/sha2_512.c src/sha3_api.c \
            src/sha3_f1600.c src/slh_dsa.c src/slh_prehash.c \
            src/slh_sha2.c src/slh_shake.c

ALGO_SRCS += $(LAB4_SRCS)
MATH_SRCS = lib/math_x.c lib/table_log.c lib/ext_gcd.c
HELPERS_C = helpers/randonm.c
HELPERS_CPP = helpers/file.cpp helpers/utils.cpp helpers/colorise.cpp

# Объектные файлы
ALGO_OBJS = $(ALGO_SRCS:.c=.o)
MATH_OBJS = $(MATH_SRCS:.c=.o)
HELPERS_C_OBJS = $(HELPERS_C:.c=.o)
HELPERS_CPP_OBJS = $(HELPERS_CPP:.cpp=.o)

ALL_OBJS = $(ALGO_OBJS) $(MATH_OBJS) $(HELPERS_C_OBJS) $(HELPERS_CPP_OBJS)

# Исходники, входящие в динамическую библиотеку (без main.cpp и тестов)
SHARED_SRCS = $(ALGO_SRCS) $(MATH_SRCS) $(HELPERS_C) $(HELPERS_CPP) src/alphabet.c
SHARED_OBJS = $(addprefix $(PIC_DIR)/,$(SHARED_SRCS:.c=.o))
SHARED_OBJS := $(SHARED_OBJS:.cpp=.o)

MAIN_SRC = main.cpp
TEST_SRC = test/test_math.c test/test_lab03.c

.PHONY: all clean run lib shared

all: $(TARGET)

# Шаблонные правила компиляции для .c и .cpp файлов
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Правило для статической библиотеки математики (libmath.a)
$(LIB_MATH): $(MATH_OBJS)
	@mkdir -p dist
	ar rcs $(LIB_MATH) $(MATH_OBJS)

# Правило для статической библиотеки криптоалгоритмов (libcrypto.a)
$(LIB_CRYPTO): $(ALGO_OBJS) $(HELPERS_C_OBJS) $(HELPERS_CPP_OBJS) $(LIB_MATH)
	@mkdir -p dist
	ar rcs $(LIB_CRYPTO) $(ALGO_OBJS) $(HELPERS_C_OBJS) $(HELPERS_CPP_OBJS)

lib: $(LIB_MATH) $(LIB_CRYPTO)

# PIC-объекты для динамической библиотеки
$(PIC_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(PIC_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -fPIC -c $< -o $@

# Динамическая библиотека: все алгоритмы, математика и хелперы
$(SHARED_LIB): $(SHARED_OBJS)
	@mkdir -p dist
	$(CXX) -shared -Wl,-soname,$(SHARED_SONAME) -o $@ $(SHARED_OBJS)

shared: $(SHARED_LIB)

# Сборка финального бинарника с использованием обеих библиотек и тестов
$(TARGET): $(LIB_MATH) $(LIB_CRYPTO) $(MAIN_SRC) $(TEST_SRC)
	@mkdir -p dist
	$(CXX) $(CXXFLAGS) $(MAIN_SRC) $(TEST_SRC) $(LIB_CRYPTO) $(LIB_MATH) -o $(TARGET)
	@rm -f $(ALL_OBJS)

clean:
	rm -rf dist
	rm -rf build
	rm -f src/*.o lib/*.o helpers/*.o
	rm -f mlkem_native/*.o mldsa_native/*.o

run: all
	./$(TARGET)
