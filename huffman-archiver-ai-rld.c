#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <wchar.h>

#define ALPHABET_SIZE 256
#define MAX_NODES (2 * ALPHABET_SIZE - 1)
#define MAGIC "HUF1"
#define IO_BUF_SIZE 65536

typedef struct {
    uint64_t freq;
    int left;
    int right;
    uint8_t symbol;
    bool is_leaf;
} Node;

typedef struct {
    uint8_t bits[32];
    uint16_t length;
} Code;

// Безопасный вывод UTF-16 строк в консоль Windows (не зависит от chcp)
static void print_w(HANDLE hOut, const wchar_t *msg) {
    DWORD written;
    if (!WriteConsoleW(hOut, msg, (DWORD)wcslen(msg), &written, NULL)) {
        // Резервный вывод, если поток перенаправлен в файл
        fwprintf(hOut == GetStdHandle(STD_ERROR_HANDLE) ? stderr : stdout, L"%ls", msg);
    }
}

static int build_tree(const uint64_t freq[ALPHABET_SIZE], Node nodes[MAX_NODES]) {
    int count = 0;
    bool used[MAX_NODES] = {false};

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            nodes[count] = (Node){
                .freq = freq[i],
                .left = -1,
                .right = -1,
                .symbol = (uint8_t)i,
                .is_leaf = true
            };
            count++;
        }
    }

    if (count == 0) return -1;

    if (count == 1) {
        nodes[1] = (Node){
            .freq = nodes[0].freq,
            .left = 0,
            .right = -1,
            .symbol = 0,
            .is_leaf = false
        };
        return 1;
    }

    int total_nodes = count;
    while (true) {
        int min1 = -1, min2 = -1;

        for (int i = 0; i < total_nodes; i++) {
            if (used[i]) continue;
            if (min1 == -1 || nodes[i].freq < nodes[min1].freq) {
                min2 = min1;
                min1 = i;
            } else if (min2 == -1 || nodes[i].freq < nodes[min2].freq) {
                min2 = i;
            }
        }

        if (min2 == -1) return min1;

        used[min1] = true;
        used[min2] = true;

        nodes[total_nodes] = (Node){
            .freq = nodes[min1].freq + nodes[min2].freq,
            .left = min1,
            .right = min2,
            .symbol = 0,
            .is_leaf = false
        };
        total_nodes++;
    }
}

static void generate_codes(const Node nodes[MAX_NODES], int idx, Code codes[ALPHABET_SIZE], Code current) {
    if (idx < 0) return;

    if (nodes[idx].is_leaf) {
        codes[nodes[idx].symbol] = current;
        return;
    }

    if (nodes[idx].left != -1) {
        Code left_code = current;
        left_code.bits[left_code.length / 8] &= ~(1u << (7 - (left_code.length % 8)));
        left_code.length++;
        generate_codes(nodes, nodes[idx].left, codes, left_code);
    }

    if (nodes[idx].right != -1) {
        Code right_code = current;
        right_code.bits[right_code.length / 8] |= (1u << (7 - (right_code.length % 8)));
        right_code.length++;
        generate_codes(nodes, nodes[idx].right, codes, right_code);
    }
}

static bool compress_file(const wchar_t *in_path, const wchar_t *out_path, HANDLE hErr) {
    FILE *in = _wfopen(in_path, L"rb");
    if (!in) {
        print_w(hErr, L"Ошибка: не удалось открыть входной файл.\n");
        return false;
    }

    uint64_t freq[ALPHABET_SIZE] = {0};
    uint64_t orig_size = 0;
    uint8_t io_buf[IO_BUF_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(io_buf, 1, IO_BUF_SIZE, in)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            freq[io_buf[i]]++;
        }
        orig_size += bytes_read;
    }

    FILE *out = _wfopen(out_path, L"wb");
    if (!out) {
        print_w(hErr, L"Ошибка: не удалось создать выходной файл.\n");
        fclose(in);
        return false;
    }

    fwrite(MAGIC, 1, 4, out);
    fwrite(&orig_size, sizeof(orig_size), 1, out);

    if (orig_size == 0) {
        fclose(in);
        fclose(out);
        return true;
    }

    uint16_t unique_symbols = 0;
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (freq[i] > 0) unique_symbols++;
    }
    fwrite(&unique_symbols, sizeof(unique_symbols), 1, out);

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            uint8_t sym = (uint8_t)i;
            fwrite(&sym, 1, 1, out);
            fwrite(&freq[i], sizeof(uint64_t), 1, out);
        }
    }

    Node nodes[MAX_NODES];
    int root = build_tree(freq, nodes);
    Code codes[ALPHABET_SIZE] = {0};
    Code empty = {0};
    generate_codes(nodes, root, codes, empty);

    // Сброс позиции для файлов > 4 ГБ под Windows
    _fseeki64(in, 0, SEEK_SET);

    uint8_t out_buf[IO_BUF_SIZE];
    size_t out_idx = 0;
    uint8_t out_byte = 0;
    int bit_pos = 0;

    while ((bytes_read = fread(io_buf, 1, IO_BUF_SIZE, in)) > 0) {
        for (size_t b = 0; b < bytes_read; b++) {
            Code c = codes[io_buf[b]];
            for (uint16_t i = 0; i < c.length; i++) {
                uint8_t bit = (c.bits[i / 8] >> (7 - (i % 8))) & 1u;
                if (bit) {
                    out_byte |= (1u << (7 - bit_pos));
                }
                bit_pos++;
                if (bit_pos == 8) {
                    out_buf[out_idx++] = out_byte;
                    if (out_idx == IO_BUF_SIZE) {
                        fwrite(out_buf, 1, IO_BUF_SIZE, out);
                        out_idx = 0;
                    }
                    out_byte = 0;
                    bit_pos = 0;
                }
            }
        }
    }

    if (bit_pos > 0) {
        out_buf[out_idx++] = out_byte;
    }
    if (out_idx > 0) {
        fwrite(out_buf, 1, out_idx, out);
    }

    fclose(in);
    fclose(out);
    return true;
}

static bool decompress_file(const wchar_t *in_path, const wchar_t *out_path, HANDLE hErr) {
    FILE *in = _wfopen(in_path, L"rb");
    if (!in) {
        print_w(hErr, L"Ошибка: не удалось открыть архив.\n");
        return false;
    }

    char magic[4];
    if (fread(magic, 1, 4, in) != 4 || memcmp(magic, MAGIC, 4) != 0) {
        print_w(hErr, L"Ошибка: неверный формат архива.\n");
        fclose(in);
        return false;
    }

    uint64_t orig_size = 0;
    if (fread(&orig_size, sizeof(orig_size), 1, in) != 1) {
        print_w(hErr, L"Ошибка чтения размера.\n");
        fclose(in);
        return false;
    }

    FILE *out = _wfopen(out_path, L"wb");
    if (!out) {
        print_w(hErr, L"Ошибка: не удалось создать выходной файл.\n");
        fclose(in);
        return false;
    }

    if (orig_size == 0) {
        fclose(in);
        fclose(out);
        return true;
    }

    uint16_t unique_symbols = 0;
    if (fread(&unique_symbols, sizeof(unique_symbols), 1, in) != 1) {
        print_w(hErr, L"Ошибка чтения заголовка.\n");
        fclose(in);
        fclose(out);
        return false;
    }

    uint64_t freq[ALPHABET_SIZE] = {0};
    for (uint16_t i = 0; i < unique_symbols; i++) {
        uint8_t sym;
        uint64_t f;
        if (fread(&sym, 1, 1, in) != 1 || fread(&f, sizeof(uint64_t), 1, in) != 1) {
            print_w(hErr, L"Поврежденная таблица частот.\n");
            fclose(in);
            fclose(out);
            return false;
        }
        freq[sym] = f;
    }

    Node nodes[MAX_NODES];
    int root = build_tree(freq, nodes);
    if (root < 0) {
        print_w(hErr, L"Ошибка построения дерева.\n");
        fclose(in);
        fclose(out);
        return false;
    }

    uint8_t in_buf[IO_BUF_SIZE];
    uint8_t out_buf[IO_BUF_SIZE];
    size_t out_idx = 0;
    size_t bytes_read;
    uint64_t decoded_bytes = 0;
    int curr = root;

    while (decoded_bytes < orig_size && (bytes_read = fread(in_buf, 1, IO_BUF_SIZE, in)) > 0) {
        for (size_t b = 0; b < bytes_read && decoded_bytes < orig_size; b++) {
            uint8_t byte = in_buf[b];
            for (int bit_pos = 0; bit_pos < 8 && decoded_bytes < orig_size; bit_pos++) {
                uint8_t bit = (byte >> (7 - bit_pos)) & 1u;
                curr = bit ? nodes[curr].right : nodes[curr].left;

                if (curr < 0) {
                    print_w(hErr, L"Ошибка декодирования потока.\n");
                    fclose(in);
                    fclose(out);
                    return false;
                }

                if (nodes[curr].is_leaf) {
                    out_buf[out_idx++] = nodes[curr].symbol;
                    if (out_idx == IO_BUF_SIZE) {
                        fwrite(out_buf, 1, IO_BUF_SIZE, out);
                        out_idx = 0;
                    }
                    decoded_bytes++;
                    curr = root;
                }
            }
        }
    }

    if (out_idx > 0) {
        fwrite(out_buf, 1, out_idx, out);
    }

    fclose(in);
    fclose(out);

    if (decoded_bytes != orig_size) {
        print_w(hErr, L"Ошибка: неожиданный конец архива.\n");
        return false;
    }
    return true;
}

int wmain(int argc, wchar_t *argv[]) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hErr = GetStdHandle(STD_ERROR_HANDLE);

    if (argc != 4) {
        print_w(hErr, L"Использование:\n");
        print_w(hErr, L"  Сжать:       huff.exe c <входной_файл> <архив>\n");
        print_w(hErr, L"  Распаковать: huff.exe d <архив> <выходной_файл>\n");
        return EXIT_FAILURE;
    }

    if (wcscmp(argv[1], L"c") == 0) {
        if (!compress_file(argv[2], argv[3], hErr)) return EXIT_FAILURE;
        print_w(hOut, L"Файл успешно сжат.\n");
    } else if (wcscmp(argv[1], L"d") == 0) {
        if (!decompress_file(argv[2], argv[3], hErr)) return EXIT_FAILURE;
        print_w(hOut, L"Файл успешно распакован.\n");
    } else {
        print_w(hErr, L"Неизвестная команда. Используйте 'c' или 'd'.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
