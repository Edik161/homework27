// homework27.cpp: определяет точку входа для приложения.
//

#include "homework27.h"


// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДЛЯ ФАЙЛОВ ====================

void Doc::run(TaskInterfaice& task)
{
    std::cout << "Doc running task: " << task.getTaskName() << " -> ";
    task.doTask(*this);
}

void Image::run(TaskInterfaice& task)
{
    std::cout << "Image running task: " << task.getTaskName() << " -> ";
    task.doTask(*this);
}

void Video::run(TaskInterfaice& task)
{
    std::cout << "Video running task: " << task.getTaskName() << " -> ";
    task.doTask(*this);
}

// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДЛЯ SAVE ====================

void Save::doTask(const Doc& doc)
{
    std::cout << "save Doc file\n";
    doc.specificDocMethod();
}

void Save::doTask(const Image& img)
{
    std::cout << "save Image file\n";
    img.specificImageMethod();
}

void Save::doTask(const Video& video)
{
    std::cout << "save Video file\n";
    video.specificVideoMethod();
}

// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДЛЯ REMOVE SPACES ====================

void RemoveSpaces::doTask(const Doc& doc)
{
    std::cout << "remove spaces in Doc file\n";
}

void RemoveSpaces::doTask(const Image& img)
{
    std::cout << "remove spaces in Image file (not applicable)\n";
}

void RemoveSpaces::doTask(const Video& video)
{
    std::cout << "remove spaces in Video file (not applicable)\n";
}

// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДЛЯ CONVERT TO PDF ====================

void ConvertToPDF::doTask(const Doc& doc)
{
    std::cout << "convert Doc to PDF\n";
}

void ConvertToPDF::doTask(const Image& img)
{
    std::cout << "convert Image to PDF\n";
}

void ConvertToPDF::doTask(const Video& video)
{
    std::cout << "convert Video to PDF (not applicable)\n";
}

// ==================== РЕАЛИЗАЦИЯ МЕТОДОВ ДЛЯ PRINT INFO ====================

void PrintInfo::doTask(const Doc& doc)
{
    std::cout << "Printing Doc info - Type: " << doc.getTypeName() << "\n";
}

void PrintInfo::doTask(const Image& img)
{
    std::cout << "Printing Image info - Type: " << img.getTypeName() << "\n";
}

void PrintInfo::doTask(const Video& video)
{
    std::cout << "Printing Video info - Type: " << video.getTypeName() << "\n";
}

// ==================== УТИЛИТАРНЫЕ ФУНКЦИИ ====================

void processFileCollection(const std::vector<FileInterfaice*>& files, TaskInterfaice& task)
{
    std::cout << "\n=== Processing collection with task: " << task.getTaskName() << " ===\n";
    for (auto file : files) {
        if (file) {
            file->run(task);
        }
    }
}

void demonstrateAllTasks(FileInterfaice& file)
{
    std::cout << "\n=== Demonstrating all tasks for: " << file.getTypeName() << " ===\n";
    
    Save saveTask;
    RemoveSpaces removeSpacesTask;
    ConvertToPDF convertTask;
    PrintInfo printTask;
    
    file.run(saveTask);
    file.run(removeSpacesTask);
    file.run(convertTask);
    file.run(printTask);
}


int main()
{
    setlocale(LC_ALL, "Rus");
    std::cout << "ПАТТЕРН ПОСЕТИТЕЛЬ (FILE SYSTEM)\n";
    
    // Создаем файлы разных типов
    Doc doc;
    Image image;
    Video video;
    
    // Создаем задачи (visitors)
    Save saveTask;
    RemoveSpaces removeSpacesTask;
    ConvertToPDF convertTask;
    PrintInfo printTask;
    
    std::cout << "\n1. Индивидуальная обработка файлов:\n";
    
    std::cout << "\n--- Doc файл ---\n";
    doc.run(saveTask);
    doc.run(removeSpacesTask);
    doc.run(convertTask);
    doc.run(printTask);
    
    std::cout << "\n--- Image файл ---\n";
    image.run(saveTask);
    image.run(removeSpacesTask);
    image.run(convertTask);
    image.run(printTask);
    
    std::cout << "\n--- Video файл ---\n";
    video.run(saveTask);
    video.run(removeSpacesTask);
    video.run(convertTask);
    video.run(printTask);
    
    // Работа с коллекцией файлов
    std::vector<FileInterfaice*> files = {&doc, &image, &video};
    
    processFileCollection(files, saveTask);
    processFileCollection(files, removeSpacesTask);
    processFileCollection(files, convertTask);
    processFileCollection(files, printTask);
    
    // Демонстрация всех задач для каждого файла
    std::cout << "\n2. Демонстрация всех задач для каждого файла:\n";
    demonstrateAllTasks(doc);
    demonstrateAllTasks(image);
    demonstrateAllTasks(video);
    
    // Работа с умными указателями
    std::cout << "\n3. Работа с умными указателями:\n";
    std::vector<std::unique_ptr<FileInterfaice>> smartFiles;
    smartFiles.push_back(std::make_unique<Doc>());
    smartFiles.push_back(std::make_unique<Image>());
    smartFiles.push_back(std::make_unique<Video>());
    
    for (auto& file : smartFiles) {
        file->run(saveTask);
    }
    
    std::cout << "\nПрограмма завершена успешно!\n";
    return 0;
}
