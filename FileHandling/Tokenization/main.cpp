#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

int main(int argc, char**argv)
{
    if(argc != 2)
    {
        std::cout << "ERROR: Illegal number of arguments!" << std::endl;
        std::cout << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }
    std::string file_name(argv[1]);
    std::cout << "Start parsing file: " << file_name << std::endl;

    std::ifstream file_s;
    file_s.open(file_name);
    if(!file_s.is_open())
    {
        std::cout << "ERROR: Could not open file: " << file_name << std::endl;
        return 1;
    }

    std::string line;
    // read lines in the file
    std::vector<std::string> fields_in_line;
    std::vector<std::vector<std::string>> lines_in_file;
    while(std::getline(file_s, line))
    {
        std::stringstream line_ss(line);
        // read fields in one line, separated by comma
        std::string field;
        while(std::getline(line_ss, field, ','))
        {
            fields_in_line.push_back(std::move(field));
        }
        lines_in_file.push_back(std::move(fields_in_line));
    }

    file_s.close();

    std::cout << "file: " << file_name << " parsed succesfully!" << std::endl;

    // write to new file with spaces as separator
    std::ofstream new_file_s;
    std::string new_file_name = file_name + ".new";

    std::cout << "Start creating new file that has spaces as separator: " << new_file_name << std::endl;

    new_file_s.open(new_file_name);
    if(!new_file_s.is_open())
    {
        std::cout << "ERROR: Could not open new file: " << new_file_name << std::endl;
        return 1;
    }
    

    for(auto& line_vec : lines_in_file)
    {
        unsigned int index = 1;
        for(auto& field : line_vec)
        {
            new_file_s << field;
            if(index < line_vec.size())
            {
                new_file_s << " ";
            }
            index++;
        }
        new_file_s << std::endl;
    }
    std::cout << "New file created!" << std::endl;

}