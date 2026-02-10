#include <iostream>
#include <string>
struct Book {
    using FormatType = std::string;  
    using SizeType = size_t;         
    using TitleType = std::string;    
    using AuthorType = std::string;  
    using IsForChildrenType = bool;    
    using PageCountType = size_t;      
    using UploadDateType = std::string;
    FormatType format;
    SizeType size;
    TitleType title;
    AuthorType author;
    IsForChildrenType isForChildren;
    PageCountType pageCount;
    UploadDateType uploadDate;
    bool operator<(const Book& other) const {
        return size < other.size;
    }
    bool operator ==(const Book& other) const {
        return size == other.size;
    }
    friend std::ostream& operator<<(std::ostream& os, const Book& book) {
        os << "Название: " << book.title << "\n"
            << "Автор: " << book.author << "\n"
            << "Формат: " << book.format << "\n"
            << "Размер: " << book.size << " байт\n"
            << "Для детей: " << (book.isForChildren ? "Да" : "Нет") << "\n"
            << "Количество страниц: " << book.pageCount << "\n"
            << "Дата загрузки: " << book.uploadDate << "\n";
        return os;
    }
};
int main() {
    setlocale(LC_CTYPE, "Russian");
    Book book1 = { "pdf", 204800, "Великий Гэтсби", "Ф. Скотт Фицджеральд", false, 180, "2023-10-01" };
    Book book2 = { "txt", 204800, "Гарри Поттер и философский камень", "Дж. К. Роулинг", true, 223, "2023-10-02" };
    if (book1 < book2) {
        std::cout << book1.title << " меньше, чем " << book2.title << "\n";
    }
    else {
        std::cout << book1.title << " больше или равен, чем " << book2.title << "\n";
    }
   
    if (book1 == book2) {
        std::cout << book1.title << " равен " << book2.title << "\n";
    }
    else {
        std::cout << book1.title << " не равен " << book2.title << "\n";
    }
    std::cout << "\nИнформация о книге:\n" << book1;

    return 0;
}