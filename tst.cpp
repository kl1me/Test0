// шолков егор кмб2
#include <iostream>
#include <fstream>
using namespace std;

const int n = 2;
const int nn = 4; // размер страницы - кол-во элементов на странице
struct item;

struct page {
    short m;            // число элементов на странице
    page* p0;           // указатель на левую страницу-потомка
    item* elements[nn]; // массив указателей
};

struct item {
    int data;
    page* child_page; // указатель на соответствующего сына
    int count;        // счетчик элементов
};

typedef page* page_ref;
bool h;
item u;

// Функция поиска и вставки элемента в B-дерево
void search(int insert_data, page_ref page_node, bool& h, item& node) {
    if (page_node == NULL) {
        node.data = insert_data;
        node.count = 1;
        node.child_page = NULL;
        h = true;
    }
    else {
        int l = 0;
        int r = page_node->m - 1;
        int k = 0;
        bool found = false;

        while (l <= r) {
            k = (l + r) / 2;
            if (insert_data == page_node->elements[k]->data) {
                found = true;
                break;
            }
            else if (insert_data < page_node->elements[k]->data) {
                r = k - 1;
            }
            else {
                l = k + 1;
            }
        }

        if (found) {
            page_node->elements[k]->count++;
            h = false;
            return;
        }

        page_ref q;
        if (r == -1) {
            q = page_node->p0;
        }
        else {
            q = page_node->elements[r]->child_page;
        }

        search(insert_data, q, h, u);

        if (h) {
            if (page_node->m < nn) {
                int i = page_node->m;
                while (i > r + 1) {
                    page_node->elements[i] = page_node->elements[i - 1];
                    i--;
                }
                page_node->elements[r + 1] = new item(u);
                page_node->m++;
                h = false;
            }
            else {
                page_ref b = new page();
                b->m = 0;
                b->p0 = NULL;

                item median;
                if (r < n) {
                    median = *page_node->elements[n - 1];

                    int i = n - 1;
                    while (i > r + 1) {
                        page_node->elements[i] = page_node->elements[i - 1];
                        i--;
                    }
                    page_node->elements[r + 1] = new item(u);

                    int j = 0;
                    while (j < n) {
                        b->elements[j] = page_node->elements[j + n];
                        b->m++;
                        j++;
                    }
                }
                else {
                    median = *page_node->elements[n];

                    int j = 0;
                    while (j < n - 1) {
                        b->elements[j] = page_node->elements[j + n + 1];
                        b->m++;
                        j++;
                    }

                    int pos = r - n;
                    int i = b->m;
                    while (i > pos) {
                        b->elements[i] = b->elements[i - 1];
                        i--;
                    }
                    b->elements[pos] = new item(u);
                    b->m++;
                }

                page_node->m = n;
                b->p0 = median.child_page;
                median.child_page = b;
                node = median;
                h = true;
            }
        }
    }
}

void underflow(page* c, page* a, int s, bool& h) {
    page* b;
    int i, k;

    // Выбираем правого соседа для перераспределения элементов
    if (s < c->m) {
        b = c->elements[s]->child_page;
        k = (b->m - n) / 2; // Вычисляем количество элементов для перераспределения

        if (k > 0) {
            // Случай 1: Перераспределение элементов между страницами
            a->elements[a->m] = c->elements[s];
            a->elements[a->m]->child_page = b->p0;
            a->m++;

            // Перемещаем k-1 элементов из правого соседа
            i = 0;
            while (i < k - 1) {
                a->elements[a->m] = b->elements[i];
                a->m++;
                i++;
            }

            // Поднимаем разделяющий элемент из правого соседа
            c->elements[s] = b->elements[k - 1];
            b->p0 = c->elements[s]->child_page;
            c->elements[s]->child_page = b;
            b->m -= k;

            // Сдвигаем оставшиеся элементы в правом соседе
            i = 0;
            while (i < b->m) {
                b->elements[i] = b->elements[i + k];
                i++;
            }

            h = false;
        }
        else {
            // Случай 2: Слияние страниц (недостаточно элементов для перераспределения)
            a->elements[a->m] = c->elements[s];
            a->m++;

            // Переносим все элементы из правого соседа
            i = 0;
            while (i < b->m) {
                a->elements[a->m] = b->elements[i];
                a->m++;
                i++;
            }

            // Удаляем разделяющий элемент из родителя
            c->m--;
            i = s;
            while (i < c->m) {
                c->elements[i] = c->elements[i + 1];
                i++;
            }

            delete b;
            h = (c->m < n); // Проверяем, не стал ли родитель слишком маленьким
        }
    }
    else {
        // Выбираем левого соседа для перераспределения элементов
        s--;
        if (s == 0) {
            b = c->p0;
        }
        else {
            b = c->elements[s - 1]->child_page;
        }

        k = (b->m - n) / 2; // Вычисляем количество элементов для перераспределения

        if (k > 0) {
            // Случай 3: Перераспределение элементов с левым соседом
            // Сдвигаем элементы в текущей странице вправо
            i = a->m;
            while (i > 0) {
                a->elements[i] = a->elements[i - 1];
                i--;
            }

            // Добавляем разделяющий элемент из родителя
            a->elements[0] = c->elements[s];
            a->elements[0]->child_page = a->p0;
            a->m++;

            // Берем k-1 элементов из левого соседа
            i = 0;
            while (i < k - 1) {
                a->elements[i] = b->elements[b->m - k + 1 + i];
                i++;
            }

            // Поднимаем новый разделяющий элемент из левого соседа
            c->elements[s] = b->elements[b->m - k];
            a->p0 = c->elements[s]->child_page;
            c->elements[s]->child_page = a;
            b->m -= k;
            h = false;
        }
        else {
            // Случай 4: Слияние с левым соседом (недостаточно элементов для перераспределения)
            b->elements[b->m] = c->elements[s];
            b->m++;

            // Переносим все элементы из текущей страницы в левого соседа
            i = 0;
            while (i < a->m) {
                b->elements[b->m] = a->elements[i];
                b->m++;
                i++;
            }

            // Удаляем разделяющий элемент из родителя
            c->m--;
            i = s;
            while (i < c->m) {
                c->elements[i] = c->elements[i + 1];
                i++;
            }

            delete a;
            h = (c->m < n); // Проверяем, не стал ли родитель слишком маленьким
        }
    }
}

void deleteFromBTree(int x, page_ref a, bool& h) {
    if (a == NULL) {
        h = false;
        return;
    }

    int L = 0;
    int R = a->m - 1;
    int i;

    // Бинарный поиск элемента в текущей странице
    while (L <= R) {
        i = (L + R) / 2;
        if (x == a->elements[i]->data) {
            break;
        }
        else if (x < a->elements[i]->data) {
            R = i - 1;
        }
        else {
            L = i + 1;
        }
    }

    page_ref q;
    if (R == -1) {
        q = a->p0;
    }
    else {
        q = a->elements[R]->child_page;
    }

    // Если элемент найден в текущей странице
    if (L <= a->m - 1 && a->elements[L]->data == x) {
        if (q == NULL) {
            // Случай 1: Элемент найден в листовой странице
            if (a->elements[L]->count > 1) {
                a->elements[L]->count--;
                h = false;
            }
            else {
                // Удаляем элемент из страницы
                for (i = L; i < a->m - 1; i++) {
                    a->elements[i] = a->elements[i + 1];
                }
                a->m--;
                h = (a->m < n);
            }
        }
        else {
            // Случай 2: Элемент найден во внутренней странице
            // Находим максимальный элемент в левом поддереве
            page_ref p = a->elements[L]->child_page;
            while (p->p0 != NULL || p->m > 0) {
                if (p->m > 0 && p->elements[p->m - 1]->child_page != NULL) {
                    p = p->elements[p->m - 1]->child_page;
                }
                else if (p->m > 0) {
                    break;
                }
                else {
                    p = p->p0;
                }
            }

            if (p != NULL && p->m > 0) {
                // Заменяем удаляемый элемент на максимальный из левого поддерева
                // a->elements[L]->data = p->elements[p->m - 1]->data;
                a->elements[L]->data = a->p0->elements[p->m - 1]->data;
                a->elements[L]->count = a->p0->elements[p->m - 1]->count;
                // a->elements[L]->count = p->elements[p->m - 1]->count;
                // Рекурсивно удаляем заменяющий элемент
                deleteFromBTree(p->elements[p->m - 1]->data, a->elements[L]->child_page, h);
            }
            else {
                // Если левое поддерево пустое, берем минимальный из правого
                p = a->elements[L + 1]->child_page;
                while (p->p0 != NULL) {
                    p = p->p0;
                }
                a->elements[L]->data = p->elements[0]->data;
                a->elements[L]->count = p->elements[0]->count;
                deleteFromBTree(p->elements[0]->data, a->elements[L + 1]->child_page, h);
            }

            if (h) {
                underflow(a, a->elements[L]->child_page, L, h);
            }
        }
    }
    else {
        // Элемент не найден в текущей странице, продолжаем поиск в потомке
        deleteFromBTree(x, q, h);
        if (h) {
            underflow(a, q, R + 1, h);
        }
    }
}
// Функция печати B-дерева
void printTree(page_ref root, int level = 0) {
    if (root == NULL)
        return;

    cout << "lvl " << level << " (" << root->m << " эл-в): ";
    int i = 0;
    while (i < root->m) {
        cout << root->elements[i]->data << "(" << root->elements[i]->count << ") ";
        i++;
    }
    cout << endl;

    printTree(root->p0, level + 1);
    i = 0;
    while (i < root->m) {
        printTree(root->elements[i]->child_page, level + 1);
        i++;
    }
}

int main() {
    page_ref root = NULL;

    // Чтение начальных данных из файла
    int insert_data;
    bool h;
    item u;

    fstream f("text.txt");
    if (f.is_open()) {
        while (f >> insert_data) {
            search(insert_data, root, h, u);
            if (h) {
                page* q = root;
                root = new page();
                root->m = 1;
                root->p0 = q;
                root->elements[0] = new item(u);
            }
        }
        f.close();
    }

    // Вывод начального состояния дерева
    cout << "Начальное состояние B-дерева:\n";
    printTree(root);

    int del_node_data;
    cout << "Введите удаляемое значение "; cin >> del_node_data;
    while (del_node_data != 0) {
        deleteFromBTree(del_node_data, root, h);
        cout << "Дерево после удаления : " << endl;
        printTree(root, 0);
        cout << "Введите удаляемое значение "; cin >> del_node_data;

    }

    return 0;
}
