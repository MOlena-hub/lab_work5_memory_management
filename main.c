#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

void process_data() {
    // 1. Виділяємо пам'ять 
    char *buffer = (char *)malloc(1024);
    if (buffer == NULL) {
        return;
    }

    printf("[LOG] Пам'ять виділена.\n");

    // 2. Системний виклик, який може повернути помилку
    // Наприклад, спроба відкрити файл, якого не існує
    int fd = open("non_existent_file.txt", O_RDONLY);
    
    if (fd == -1) {
        perror("[ERROR] Помилка системного виклику open");
        // ВИТІК ТУТ: ми виходимо з функції через помилку, 
        // не викликавши free(buffer)
        return; 
    }

    // 3. Успішний сценарій
    printf("[LOG] Файл відкрито успішно.\n");
    close(fd);
    
    // Звільнення пам'яті відбувається тільки тут
    free(buffer);
    printf("[LOG] Пам'ять звільнена.\n");
}

int main() {
    process_data();
    return 0;
}
