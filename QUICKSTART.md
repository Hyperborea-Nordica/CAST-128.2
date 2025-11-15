# 🚀 Быстрый старт CAST-128 CLI

## Windows

### 1. Сборка (одна команда!)
```batch
build.bat
```

### 2. Использование

**Зашифровать файл:**
```batch
cast128.exe -e secret.txt secret.enc MyPassword123
```

**Расшифровать файл:**
```batch
cast128.exe -d secret.enc secret.txt MyPassword123
```

### 3. Тестирование
```batch
test.bat
```

---

## Linux / macOS

### 1. Сборка
```bash
make
```

### 2. Использование

**Зашифровать файл:**
```bash
./cast128 -e secret.txt secret.enc MyPassword123
```

**Расшифровать файл:**
```bash
./cast128 -d secret.enc secret.txt MyPassword123
```

### 3. Установка в систему (опционально)
```bash
sudo make install
```

Теперь можно использовать:
```bash
cast128 -e file.txt file.enc password
```

---

## 📝 Примечания

- **Минимальная длина пароля**: 4 символа
- **Рекомендуемая длина**: 12+ символов
- **Файлы любого размера**: Автоматический padding
- **Безопасность**: Режим CBC с случайным IV

## ⚠️ Важно

❗ **Не потеряйте пароль** - восстановление невозможно!  
❗ Храните **резервные копии** важных данных

---

## 💡 Быстрые примеры

```batch
REM Текстовый файл
cast128 -e document.txt document.enc SecretPass123

REM Изображение
cast128 -e photo.jpg photo.jpg.enc MyKey456

REM Архив
cast128 -e backup.zip backup.zip.enc StrongPassword789

REM Расшифровка
cast128 -d document.enc document.txt SecretPass123
```

---

**Полная документация**: см. [README.md](README.md)

