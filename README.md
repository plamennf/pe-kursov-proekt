# Warehouse Inventory Management System
 
A console application in C++ for managing warehouse stock, suppliers and sales. It supports role-based access (`admin`, `warehouse`, `cashier`), a global discount applied to sale prices, and an automatic financial report. Data is stored in plain CSV files.
 
Course project (Topic 7), Technical University of Sofia.

## Условие

**ТЕМА 7: Разработване на C++ система за управление на складови наличности**

Създайте конзолно приложение на C++, което да реализира складова система за управление на стоки, доставчици и продажби. Програмата трябва да поддържа ролеви достъп за потребители, прилагане на глобални отстъпки и генериране на финансови отчети.

Системата трябва да поддържа следните основни модули:

- **Продукти и Доставчици:** добавяне, изтриване, преглед и обвързване на доставчик с конкретен продукт.
- **Продажби и Отстъпки:** регистриране на продажби, изчисление на печалба и задаване на глобална отстъпка, влияеща на продажната цена.
- **Потребителски роли:** достъп до конкретни функционалности според ролята (admin, warehouse, cashier).

**Изисквания:**

- **Управление на продукти, доставчици и продажби:** Приложението да предостави възможност за операции по добавяне, редактиране, изтриване на продукти, асоцииране с доставчик, регистриране на извършени продажби и изчисляване на крайна цена спрямо зададена глобална отстъпка.
- **Ролеви достъп и финансови отчети:** Да се имплементира система за достъп според потребителската роля (admin, warehouse, cashier), както и автоматично генериране на финансов отчет за продажбите и печалбата.
- **ООП реализация и капсулация:** Приложението задължително трябва да съдържа полиморфна йерархия от класове (напр. базов клас User с производни класове за различните потребителски роли Admin, WarehouseWorker, Cashier), както и класове за продукт (Product), доставчик (Supplier) и централен управляващ клас (InventoryManager), които капсулират детайлите с private член-променливи. Да се използват динамични структури от данни (std::vector), най-малко два конструктора и public getters/setters за член-променливите.
- **Проверка на данни и права:** Необходимо е да се извършва проверка на входните данни (наличност в склада, валидни цени/отстъпки) и ограничение на достъпа според логнатия потребител.
- **Оператори и съхранение във файл:** Да се предефинира операцията `<<`, която да се използва за извеждане на данните за продуктите, продажбите и отчетите. Данните за продукти, доставчици, продажби, отстъпки и потребители да се четат и трайно да се съхраняват във външни текстови файлове.
- **UML диаграма:** Класовете и връзките между тях да се опишат с UML клас диаграма.
 
## Project structure
 
```
src/            source code (.h / .cpp)
data/           CSV data files (created on first exit)
build-*.bat/sh  build scripts
run.bat/sh      run scripts
uml.drawio      UML class diagram
documentation.docx
```
 
## Build and run
 
The build scripts take an optional argument: `1` (default) for a Debug build and `0` for a Release build. The executable is written to `build/pekp` (`build/pekp.exe` on Windows).
 
**Windows (MSVC):**
```
build-msvc.bat      :: Debug
build-msvc.bat 0    :: Release
run.bat
```
 
**Windows (MinGW):**
```
build-gcc.bat
run.bat
```
 
**Linux:**
```
./build-gcc.sh      # Debug
./build-gcc.sh 0    # Release
./run.sh
```
 
You can also open `pekp.slnx` in Visual Studio. The project uses C++20.
 
Run the program from the repository root so that the `data` folder is found.
 
## Usage
 
1. Choose `1` in the main menu and log in.
2. Use the menu of your role. Option `0` logs you out.
3. Choose `0` in the main menu to exit. **Data is saved only on exit.**
 
On the first run, when `data/users.csv` does not exist, a default account is created:
 
| Username | Password |
|----------|----------|
| `admin`  | `admin`  |
 
## Documentation
 
More extensive documentation (classes, roles and permissions, data file formats and the full source code) is located in [`documentation.docx`](documentation.docx).
 
## UML diagram
 
![UML class diagram](uml.drawio.png)
