// homework27.h : включаемый файл для стандартных системных включаемых файлов
// или включаемые файлы для конкретного проекта.

#pragma once

#include <iostream>
#include <vector>
#include <memory>

//  ПАТТЕРН ПОСЕТИТЕЛЬ (VISITOR) 

// Предварительное объявление
class TaskInterfaice;

// Базовый класс для всех файлов
class FileInterfaice
{
public:
    virtual void run(TaskInterfaice& task) = 0;
    virtual ~FileInterfaice() = default;
    
    // Виртуальный метод для получения имени типа (для демонстрации)
    virtual std::string getTypeName() const = 0;
};

// Конкретные классы файлов
class Doc final : public FileInterfaice
{
public:
    void run(TaskInterfaice& task) override;
    std::string getTypeName() const override { return "Document"; }
    
    // Специфичные методы для Doc
    void specificDocMethod() const {
        std::cout << "Doc specific method\n";
    }
};

class Image final : public FileInterfaice
{
public:
    void run(TaskInterfaice& task) override;
    std::string getTypeName() const override { return "Image"; }
    
    // Специфичные методы для Image
    void specificImageMethod() const {
        std::cout << "Image specific method\n";
    }
};

class Video final : public FileInterfaice
{
public:
    void run(TaskInterfaice& task) override;
    std::string getTypeName() const override { return "Video"; }
    
    // Специфичные методы для Video
    void specificVideoMethod() const {
        std::cout << "Video specific method\n";
    }
};

// Интерфейс посетителя
class TaskInterfaice
{
public:
    virtual void doTask(const Doc& doc) = 0;
    virtual void doTask(const Image& img) = 0;
    virtual void doTask(const Video& video) = 0;
    virtual ~TaskInterfaice() = default;
    
    // Виртуальный метод для получения имени задачи
    virtual std::string getTaskName() const = 0;
};

// Конкретные посетители
class Save final : public TaskInterfaice
{
public:
    void doTask(const Doc& doc) override;
    void doTask(const Image& img) override;
    void doTask(const Video& video) override;
    std::string getTaskName() const override { return "Save"; }
};

class RemoveSpaces final : public TaskInterfaice
{
public:
    void doTask(const Doc& doc) override;
    void doTask(const Image& img) override;
    void doTask(const Video& video) override;
    std::string getTaskName() const override { return "RemoveSpaces"; }
};

class ConvertToPDF final : public TaskInterfaice
{
public:
    void doTask(const Doc& doc) override;
    void doTask(const Image& img) override;
    void doTask(const Video& video) override;
    std::string getTaskName() const override { return "ConvertToPDF"; }
};

class PrintInfo final : public TaskInterfaice
{
public:
    void doTask(const Doc& doc) override;
    void doTask(const Image& img) override;
    void doTask(const Video& video) override;
    std::string getTaskName() const override { return "PrintInfo"; }
};

// Утилитарные функции
void processFileCollection(const std::vector<FileInterfaice*>& files, TaskInterfaice& task);
void demonstrateAllTasks(FileInterfaice& file);