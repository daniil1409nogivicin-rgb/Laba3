#include <cwchar>
#include <cstdio>
#include <chrono>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#endif

const int MAX_TEXT = 600;
const int MAX_WORDS = 50;
const int MAX_LEN = 11;

void out_ch(wchar_t c) {
    unsigned v = (unsigned)c;
    if (v < 0x80) fputc((int)v, stdout);
    else if (v >= 0x410 && v <= 0x44F) fputc((int)(v - 0x410 + 0xC0), stdout);
    else if (v == 0x401) fputc(0xA8, stdout);
    else if (v == 0x451) fputc(0xB8, stdout);
    else fputc('?', stdout);
}

void out(const wchar_t s[]) {
    for (int i = 0; s[i] != L'\0'; i++) out_ch(s[i]);
}

void out_int(long long v) {
    if (v < 0) { out_ch(L'-'); v = -v; }
    if (v >= 10) out_int(v / 10);
    out_ch((wchar_t)(L'0' + v % 10));
}

void out_fixed1(double v) {
    long long t = (long long)(v * 10 + 0.5);
    out_int(t / 10);
    out_ch(L'.');
    out_int(t % 10);
}

int my_len(const wchar_t s[]) {
    int n = 0;
    while (s[n] != L'\0') n++;
    return n;
}

int my_cmp(const wchar_t a[], const wchar_t b[]) {
    int i = 0;
    while (a[i] != L'\0' && a[i] == b[i]) i++;
    return a[i] - b[i];
}

bool is_upper(wchar_t c) { return (c >= L'A' && c <= L'Z') || (c >= 0x410 && c <= 0x42F) || c == 0x401; }
bool is_lower(wchar_t c) { return (c >= L'a' && c <= L'z') || (c >= 0x430 && c <= 0x44F) || c == 0x451; }
bool is_letter(wchar_t c) { return is_upper(c) || is_lower(c); }
bool is_digit(wchar_t c) { return c >= L'0' && c <= L'9'; }
bool is_word_char(wchar_t c) { return is_letter(c) || is_digit(c); }
bool is_punct(wchar_t c) { return c == L'.' || c == L',' || c == L'!' || c == L'?' || c == L';' || c == L':'; }

wchar_t to_upper(wchar_t c) {
    if (!is_lower(c)) return c;
    if (c == 0x451) return (wchar_t)0x401;
    return (wchar_t)(c - 0x20);
}

wchar_t to_lower(wchar_t c) {
    if (!is_upper(c)) return c;
    if (c == 0x401) return (wchar_t)0x451;
    return (wchar_t)(c + 0x20);
}

void read_line(wchar_t buf[], int size) {
    if (fgetws(buf, size, stdin) == nullptr) {
        buf[0] = L'\0';
        return;
    }
    int n = my_len(buf);
    while (n > 0 && (buf[n - 1] == L'\n' || buf[n - 1] == L'\r')) buf[--n] = L'\0';
}

int read_int() {
    wchar_t buf[32];
    read_line(buf, 32);
    int v = 0;
    for (int i = 0; buf[i] != L'\0'; i++) {
        if (is_digit(buf[i])) v = v * 10 + (buf[i] - L'0');
    }
    return v;
}

void edit_text(const wchar_t in[], wchar_t out_s[]) {
    int j = 0;
    for (int i = 0; in[i] != L'\0'; i++) {
        wchar_t c = in[i];
        if (c == L' ') {
            if (j == 0 || out_s[j - 1] == L' ') continue;
        } else if (is_punct(c)) {
            if (j > 0 && out_s[j - 1] == L' ') j--;
            if (c == L'.' && in[i + 1] == L'.' && in[i + 2] == L'.' && in[i + 3] != L'.') {
                out_s[j++] = L'.'; out_s[j++] = L'.'; out_s[j++] = L'.';
                i += 2;
                continue;
            }
            if (j > 0 && out_s[j - 1] == c) continue;
        }
        out_s[j++] = c;
    }
    if (j > 0 && out_s[j - 1] == L' ') j--;
    out_s[j] = L'\0';
}

void fix_case(wchar_t s[]) {
    int i = 0;
    while (s[i] != L'\0') {
        if (!is_word_char(s[i])) { i++; continue; }
        bool need_fix = is_lower(s[i]);
        bool first = true;
        while (is_word_char(s[i])) {
            if (need_fix) s[i] = first ? to_upper(s[i]) : to_lower(s[i]);
            first = false;
            i++;
        }
    }
}

int split_words(const wchar_t s[], wchar_t words[][MAX_LEN]) {
    int n = 0;
    int i = 0;
    while (s[i] != L'\0' && n < MAX_WORDS) {
        if (!is_word_char(s[i])) { i++; continue; }
        int k = 0;
        while (is_word_char(s[i])) {
            if (k < MAX_LEN - 1) words[n][k++] = s[i];
            i++;
        }
        words[n][k] = L'\0';
        n++;
    }
    return n;
}

bool has_digit(const wchar_t w[]) {
    for (int i = 0; w[i] != L'\0'; i++) if (is_digit(w[i])) return true;
    return false;
}

bool all_letters(const wchar_t w[]) {
    for (int i = 0; w[i] != L'\0'; i++) if (!is_letter(w[i])) return false;
    return true;
}

bool all_digits(const wchar_t w[]) {
    for (int i = 0; w[i] != L'\0'; i++) if (!is_digit(w[i])) return false;
    return true;
}

bool has_repeated_letter(const wchar_t w[]) {
    for (int i = 0; w[i] != L'\0'; i++)
        for (int j = i + 1; w[j] != L'\0'; j++)
            if (is_letter(w[i]) && to_lower(w[i]) == to_lower(w[j])) return true;
    return false;
}

bool first_repeats(const wchar_t w[]) {
    wchar_t f = to_lower(w[0]);
    for (int j = 1; w[j] != L'\0'; j++) if (to_lower(w[j]) == f) return true;
    return false;
}

bool in_set(wchar_t c, const wchar_t set[]) {
    for (int i = 0; set[i] != L'\0'; i++) if (set[i] == c) return true;
    return false;
}

void sort_copy(wchar_t w[][MAX_LEN], int n, wchar_t res[][MAX_LEN]) {
    for (int i = 0; i < n; i++) {
        int k = 0;
        while (w[i][k] != L'\0') { res[i][k] = w[i][k]; k++; }
        res[i][k] = L'\0';
    }
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (my_cmp(res[j], res[j + 1]) > 0) {
                for (int k = 0; k < MAX_LEN; k++) {
                    wchar_t t = res[j][k];
                    res[j][k] = res[j + 1][k];
                    res[j + 1][k] = t;
                }
            }
        }
    }
}

void print_words(wchar_t w[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) { out(w[i]); out_ch(L' '); }
}

void select_words(wchar_t w[][MAX_LEN], int n) {
    out(L"1-обратный 2-алфавитный 3-без цифр 4-одинаковые буквы ");
    out(L"5-первая буква повторяется 6-группы: ");
    int k = read_int();
    if (k == 1) {
        for (int i = n - 1; i >= 0; i--) { out(w[i]); out_ch(L' '); }
    } else if (k == 2) {
        wchar_t s[MAX_WORDS][MAX_LEN];
        sort_copy(w, n, s);
        print_words(s, n);
    } else if (k == 3) {
        for (int i = 0; i < n; i++) if (!has_digit(w[i])) { out(w[i]); out_ch(L' '); }
    } else if (k == 4) {
        for (int i = 0; i < n; i++) if (has_repeated_letter(w[i])) { out(w[i]); out_ch(L' '); }
    } else if (k == 5) {
        for (int i = 0; i < n; i++) if (first_repeats(w[i])) { out(w[i]); out_ch(L' '); }
    } else if (k == 6) {
        for (int g = 0; g < 3; g++) {
            for (int i = 0; i < n; i++) {
                bool l = all_letters(w[i]);
                bool d = all_digits(w[i]);
                if ((g == 0 && l) || (g == 1 && d) || (g == 2 && !l && !d)) { out(w[i]); out_ch(L' '); }
            }
        }
    } else {
        out(L"Нет такого пункта.");
    }
    out_ch(L'\n');
}

void transform_words(wchar_t w[][MAX_LEN], int n) {
    out(L"1-первая буква прописная 2-длина 3-удалить символы 4-цифры в буквы ");
    out(L"5-цифры в конец 6-вертикально 7-колонками: ");
    int k = read_int();
    if (k == 1) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; w[i][j] != L'\0'; j++) {
                wchar_t c = w[i][j];
                if (j == 0) c = to_upper(c);
                out_ch(c);
            }
            out_ch(L' ');
        }
    } else if (k == 2) {
        for (int i = 0; i < n; i++) {
            out(w[i]);
            out(L" - ");
            out_int(my_len(w[i]));
            out_ch(L'\n');
        }
    } else if (k == 3) {
        wchar_t set[MAX_LEN];
        out(L"Какие символы удалить (без пробелов): ");
        read_line(set, MAX_LEN);
        for (int i = 0; i < n; i++) {
            for (int j = 0; w[i][j] != L'\0'; j++)
                if (!in_set(w[i][j], set)) out_ch(w[i][j]);
            out_ch(L' ');
        }
    } else if (k == 4) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; w[i][j] != L'\0'; j++) {
                wchar_t c = w[i][j];
                if (c >= L'1' && c <= L'9') c = (wchar_t)(L'a' + (c - L'1'));
                out_ch(c);
            }
            out_ch(L' ');
        }
    } else if (k == 5) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; w[i][j] != L'\0'; j++) if (!is_digit(w[i][j])) out_ch(w[i][j]);
            for (int j = 0; w[i][j] != L'\0'; j++) if (is_digit(w[i][j])) out_ch(w[i][j]);
            out_ch(L' ');
        }
    } else if (k == 6) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; w[i][j] != L'\0'; j++) { out_ch(w[i][j]); out_ch(L'\n'); }
            out_ch(L'\n');
        }
    } else if (k == 7) {
        int width = 0;
        for (int i = 0; i < n; i++) if (my_len(w[i]) > width) width = my_len(w[i]);
        int cols = (n <= 6) ? 2 : 3;
        for (int i = 0; i < n; i++) {
            int pad = width - my_len(w[i]);
            for (int p = 0; p < pad; p++) out_ch(L' ');
            out(w[i]);
            out(L"   ");
            if (i % cols == cols - 1 || i == n - 1) out_ch(L'\n');
        }
    } else {
        out(L"Нет такого пункта.\n");
    }
    out_ch(L'\n');
}

void unique_words(wchar_t w[][MAX_LEN], int n) {
    for (int i = 0; i < n; i++) {
        bool seen = false;
        for (int j = 0; j < i; j++) if (my_cmp(w[j], w[i]) == 0) seen = true;
        if (!seen) { out(w[i]); out_ch(L' '); }
    }
    out_ch(L'\n');
}

int naive_search(const wchar_t t[], int n, const wchar_t p[], int m, int pos[]) {
    int cnt = 0;
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && t[i + j] == p[j]) j++;
        if (j == m) pos[cnt++] = i;
    }
    return cnt;
}

int kmp_search(const wchar_t t[], int n, const wchar_t p[], int m, int pos[]) {
    int pi[MAX_TEXT];
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
    int cnt = 0, k = 0;
    for (int i = 0; i < n; i++) {
        while (k > 0 && t[i] != p[k]) k = pi[k - 1];
        if (t[i] == p[k]) k++;
        if (k == m) {
            pos[cnt++] = i - m + 1;
            k = pi[k - 1];
        }
    }
    return cnt;
}

int boyer_moore_search(const wchar_t t[], int n, const wchar_t p[], int m, int pos[]) {
    int last[256];
    for (int c = 0; c < 256; c++) last[c] = -1;
    for (int i = 0; i < m; i++) last[p[i] & 255] = i;

    int cnt = 0, s = 0;
    while (s + m <= n) {
        int j = m - 1;
        while (j >= 0 && p[j] == t[s + j]) j--;
        if (j < 0) {
            pos[cnt++] = s;
            s += (s + m < n) ? (m - last[t[s + m] & 255]) : 1;
        } else {
            int shift = j - last[t[s + j] & 255];
            s += (shift > 0) ? shift : 1;
        }
    }
    return cnt;
}

double measure(int algo, const wchar_t t[], int n, const wchar_t p[], int m, int pos[], int reps) {
    auto start = std::chrono::steady_clock::now();
    for (int r = 0; r < reps; r++) {
        if (algo == 1) naive_search(t, n, p, m, pos);
        else if (algo == 2) kmp_search(t, n, p, m, pos);
        else boyer_moore_search(t, n, p, m, pos);
    }
    auto finish = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::micro>(finish - start).count() / reps;
}

void search_menu(const wchar_t text[], int n) {
    wchar_t pat[MAX_TEXT];
    out(L"Введите подстроку: ");
    read_line(pat, MAX_TEXT);
    int m = my_len(pat);
    if (m == 0 || m > n) {
        out(L"Неверная подстрока.\n");
        return;
    }
    static int pos[3][MAX_TEXT];
    int cnt[3];
    cnt[0] = naive_search(text, n, pat, m, pos[0]);
    cnt[1] = kmp_search(text, n, pat, m, pos[1]);
    cnt[2] = boyer_moore_search(text, n, pat, m, pos[2]);
    const wchar_t* names[3] = {L"Линейный", L"КМП", L"Бойер-Мур"};
    bool same = true;
    for (int a = 0; a < 3; a++) {
        out(names[a]);
        out(L": найдено ");
        out_int(cnt[a]);
        out(L", позиции:");
        for (int i = 0; i < cnt[a]; i++) { out_ch(L' '); out_int(pos[a][i]); }
        out_ch(L'\n');
        if (cnt[a] != cnt[0]) same = false;
        for (int i = 0; same && i < cnt[0]; i++) if (pos[a][i] != pos[0][i]) same = false;
    }
    out(L"Результаты совпадают: ");
    out(same ? L"да\n" : L"нет\n");
}

void benchmark() {
    static wchar_t t[100001];
    static wchar_t p[32];
    static int pos[100001];
    const int sizes[2] = {1000, 100000};
    const int lens[2] = {5, 20};
    out(L"Текст  Образец  Линейный,мкс  КМП,мкс  Бойер,мкс\n");
    for (int s = 0; s < 2; s++) {
        int n = sizes[s];
        unsigned x = 12345u;
        for (int i = 0; i < n; i++) {
            x = x * 1103515245u + 12345u;
            t[i] = (wchar_t)(L'a' + (x >> 16) % 4);
        }
        t[n] = L'\0';
        for (int l = 0; l < 2; l++) {
            int m = lens[l];
            for (int i = 0; i < m; i++) p[i] = t[n / 2 + i];
            p[m] = L'\0';
            int reps = (n <= 1000) ? 1000 : 20;
            double a1 = measure(1, t, n, p, m, pos, reps);
            double a2 = measure(2, t, n, p, m, pos, reps);
            double a3 = measure(3, t, n, p, m, pos, reps);
            out_int(n); out_ch(L' ');
            out_int(m); out_ch(L' ');
            out_fixed1(a1); out_ch(L' ');
            out_fixed1(a2); out_ch(L' ');
            out_fixed1(a3); out_ch(L'\n');
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(1251);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif
    static wchar_t raw[MAX_TEXT];
    static wchar_t text[MAX_TEXT];
    static wchar_t words[MAX_WORDS][MAX_LEN];

    out(L"Введите последовательность слов (в конце точка):\n");
    read_line(raw, MAX_TEXT);
    edit_text(raw, text);
    fix_case(text);
    int n = split_words(text, words);
    if (n == 0) {
        out(L"В тексте нет слов.\n");
        return 0;
    }
    out(L"Текст после редактирования: ");
    out(text);
    out(L"\nКоличество слов: ");
    out_int(n);
    out_ch(L'\n');

    int choice = -1;
    while (choice != 0) {
        out(L"\n1-показать слова 2-выборка 3-преобразование 4-поиск подстроки ");
        out(L"5-сравнение скорости 6-удалить повторы 0-выход: ");
        choice = read_int();
        if (choice == 1) {
            print_words(words, n);
            out_ch(L'\n');
        } else if (choice == 2) {
            select_words(words, n);
        } else if (choice == 3) {
            transform_words(words, n);
        } else if (choice == 4) {
            search_menu(text, my_len(text));
        } else if (choice == 5) {
            benchmark();
        } else if (choice == 6) {
            unique_words(words, n);
        }
    }
    return 0;
}
