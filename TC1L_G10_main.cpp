/*
***********************************************************************************************************
Program: main.cpp
Course: CCP6114 Programming Fundamentals
Lecture Class: TC1L
Tutorial Class: TT1L
Trimester: 2430
Member 1: 242UC244KB | KOK HUEY HUEY | KOK.HUEY.HUEY@student.mmu.edu.my | 0162011560
Member 2: 242UC244KD | LIM JOEY | LIM.JOEY@student.mmu.edu.my | 0192270150
Member 3: 242UC244K9 | LIM JIA XUAN | LIM.JIA.XUAN2@student.mmu.edu.my | 01110793037
Member 4: 242UC244KC | YAP YU NING | YAP.YU.NING@student.mmu.edu.my | 0122293817
***********************************************************************************************************
Task Distribution
Member 1: Update function, structures for row and table
Member 2: Delete function, process file function
Member 3: Create table function, insert row function
Member 4: Select all function, select count function, trim function, split string function, flowchart
***********************************************************************************************************
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// Function Prototypes
struct Row;
struct Table;
string trim(const string &str);
void createTable(Table &table, const string &statement, ofstream &fout);
void insertRow(Table &table, const string &statement, ofstream &fout);
void selectAll(const Table &table, ofstream &fout);
void selectCount(const Table &table, ofstream &fout);
void deleteRow(Table &table, const string &statement, ofstream &fout);
void updateRow(Table &table, const string &statement, ofstream &fout);
void processFile(const string &inputFile, const string &outputFile);
void splitString(const string &str, char delimiter, vector<string> &tokens);

int main()
{
    string inputFile = "fileInput1.mdb";
    string outputFile = "fileOutput1.txt";
    processFile(inputFile, outputFile);
    return 0;
}

struct Row
{
    vector<string> data;    // vector to store value for each column in row
};

struct Table
{
    string name;
    vector<string> columns;
    vector<string> columnTypes;
    vector<Row> rows;
};

// Trim function
string trim(const string &str)
{
    int start = str.find_first_not_of(" \t\n\r"); // find first non-whitespace
    int end = str.find_last_not_of(" \t\n\r"); // find last non-whitespaces

    if (start == string::npos)         // if no non-whitespace characters are found, return an empty string
    {
        return ""; // empty string
    }

    return str.substr(start, end - start + 1); //starts at 'start' and ends at 'end'
}

// Split function
void splitString(const string &str, char delimiter, vector<string> &tokens)
{
    int start = 0, end;
    while ((end = str.find(delimiter, start)) != string::npos)
    {
        tokens.push_back(trim(str.substr(start, end - start))); // add the trimmed substr to tokens
        start = end + 1;
    }
    tokens.push_back(trim(str.substr(start))); // add the last token
}

// Create Table
void createTable(Table &table, const string &statement, ofstream &fout)
{
    int startPos = statement.find('(');      //find (
    string columnStr = statement;

    if (startPos != string::npos)          //ensure a valid ( exist
    {
        table.name = trim(statement.substr(13, startPos - 13)); // extract table name
        columnStr = statement.substr(startPos + 1); // extract column definitions

        int endPos = columnStr.find(')');
        if (endPos != string::npos)
        {
            columnStr = columnStr.substr(0, endPos); // get the column definitions before ')'
        }
        else
        {
            cout << "> Error: Missing closing parenthesis in CREATE TABLE." << endl;
            fout << "> Error: Missing closing parenthesis in CREATE TABLE." << endl;
            return;
        }

        vector<string> columnDefs;
        splitString(columnStr, ',', columnDefs);   // split column definitions into separated columns

        if (columnDefs.size() > 10)      // check for a maximum of 10 columns
        {
            cout << "> Error: CREATE TABLE cannot have more than 10 columns." << endl;
            fout << "> Error: CREATE TABLE cannot have more than 10 columns." << endl;
            exit(EXIT_FAILURE);
        }

        for (const auto &col : columnDefs)
        {
            int spacePos = col.find(' ');        //find the position of the first space in the column definition
            if (spacePos != string::npos)        //check if a space is found
            {
                // extract column name and type
                string columnName = trim(col.substr(0, spacePos));
                string columnType = trim(col.substr(spacePos + 1));
                table.columns.push_back(columnName);
                table.columnTypes.push_back(columnType);
            }
            else
            {
                cout << "> Error: Missing column type for column definition: " << col << endl;
                fout << "> Error: Missing column type for column definition: " << col << endl;
                return;
            }
        }

        // output CREATE TABLE statements
        cout << "> CREATE TABLE " << table.name << " (\n";
        fout << "> CREATE TABLE " << table.name << " (\n";
        for (int i = 0; i < table.columns.size(); ++i)
        {
            string columnType = table.columnTypes[i];
            fout << "    " << table.columns[i] << " " << columnType;
            cout << "    " << table.columns[i] << " " << columnType;
            if (i < table.columns.size() - 1)
            {
                cout << ",";
                fout << ",";
            }

            cout << "\n";
            fout << "\n";
        }
        fout << ");\n";
        cout << ");\n";
    }
    else
    {
        cout << "> Error: Invalid CREATE TABLE syntax." << endl;
        fout << "> Error: Invalid CREATE TABLE syntax." << endl;
    }
}

// Insert Row
void insertRow(Table &table, const string &statement, ofstream &fout)
{
    int posValues = statement.find("VALUES");    // find position of VALUE
    int posInto = statement.find("INSERT INTO");       // find position of INSERT INTO

    if (posInto != string::npos && posValues != string::npos)
    {
        int tableNameStart = statement.find(" ", posInto + 11);    // find table name
        int tableNameEnd = statement.find("(", tableNameStart);
        if (tableNameStart == string::npos || tableNameEnd == string::npos)
        {
            cout << "> Error: Invalid INSERT syntax." << endl;
            fout << "> Error: Invalid INSERT syntax." << endl;
            return;
        }

        string tableName = trim(statement.substr(tableNameStart, tableNameEnd - tableNameStart));   // extract table name
        if (tableName != table.name)              // check if match with the actual table name
        {
            cout << "> Error: Table '" << tableName << "' does not exist." << endl;
            fout << "> Error: Table '" << tableName << "' does not exist." << endl;
            return;
        }

        int valuesStart = statement.find('(', posValues);     // find ( start from VALUES
        if (valuesStart == string::npos)
        {
            cout << "> Error: Invalid INSERT syntax." << endl;
            fout << "> Error: Invalid INSERT syntax." << endl;
            return;
        }
        valuesStart += 1;                                   // +1 to skip the parenthesis (
        int valuesEnd = statement.find(")", valuesStart);         // find closing parenthesis that end the list of VALUES
        if (valuesEnd == string::npos)
        {
            cout << "> Error: Invalid INSERT syntax." << endl;
            fout << "> Error: Invalid INSERT syntax." << endl;
            return;
        }

        string valuesStr = statement.substr(valuesStart, valuesEnd - valuesStart);   // extract the values string without parenthesis

        vector<string> tokens;
        splitString(valuesStr, ',', tokens);         // split the strings into part by commas
                                                     // stored in tokens

        for (auto &token : tokens)
        {
            token = trim(token);
            if (token.front() == '\'' && token.back() == '\'')
            {
                token = token.substr(1, token.size() - 2);  // remove quotes around str literals
            }
        }

        if (tokens.size() != table.columns.size())
        {
            cout << "> Error: Column count mismatch." << endl;
            fout << "> Error: Column count mismatch." << endl;

            return;
        }

        Row row;
        row.data = tokens;        //assign to tokens to rowdata
        table.rows.push_back(row);

        cout << "> INSERT INTO " << table.name << "(";
        fout << "> INSERT INTO " << table.name << "(";
        for (int i = 0; i < table.columns.size(); ++i)
        {
            cout << table.columns[i];
            fout << table.columns[i];
            if (i < table.columns.size() - 1)
            {
                cout << ",";                    // print each column name separated by comma
                fout << ",";
            }
        }
        cout << ") VALUES (";
        fout << ") VALUES (";
        for (int i = 0; i < tokens.size(); ++i)
        {
            cout << "'" << tokens[i] << "'";
            fout << "'" << tokens[i] << "'";          // print each token (which hold the value)
            if (i < tokens.size() - 1)
            {
                cout << ",";
                fout << ",";
            }
        }
        cout << ");" << endl;
        fout << ");" << endl;
    }
    else
    {
        cout << "> Error: Invalid INSERT syntax." << endl;
        fout << "> Error: Invalid INSERT syntax." << endl;
    }
}

// Select All
void selectAll(const Table &table, ofstream &fout)
{
    cout << "> SELECT * FROM " << table.name << ";\n";
    fout << "> SELECT * FROM " << table.name << ";\n";

    for (int i = 0; i < table.columns.size(); ++i)     // print all columns and separate by ,
    {
        cout << table.columns[i];
        fout << table.columns[i];
        if (i < table.columns.size() - 1)
        {
            cout << ",";
            fout << ",";
        }
    }
    cout << endl;
    fout << endl;

    for (const auto &row : table.rows)              // print all rows and separate by ,
    {
        for (int i = 0; i < row.data.size(); ++i)
        {
            cout << row.data[i];
            fout << row.data[i];
            if (i < row.data.size() - 1)
            {
                cout << ",";
                fout << ",";
            }
        }
        cout << endl;
        fout << endl;
    }
}

// Select Count
void selectCount(const Table &table, ofstream &fout)
{
    cout << "> SELECT COUNT(*) FROM " << table.name << ";\n";
    fout << "> SELECT COUNT(*) FROM " << table.name << ";\n";
    cout << table.rows.size() << endl;
    fout << table.rows.size() << endl;
}

// Update Row
void updateRow(Table &table, const string &statement, ofstream &fout)
{
    int setPos = statement.find("SET");  //find position for SET
    int wherePos = statement.find("WHERE");  //find position for WHERE

    if (setPos == string::npos || wherePos == string::npos)   // error if SET WHERE not found
    {
        cout << "> Error: Invalid UPDATE syntax." << endl;
        fout << "> Error: Invalid UPDATE syntax." << endl;
        return;
    }

    string setClause = trim(statement.substr(setPos + 3, wherePos - setPos - 3));  // extract the statement between SET and WHERE
    int eqPos = setClause.find('=');  // find = which between the columnToUpdate and newValue
    if (eqPos == string::npos)
    {
        cout << "> Error: Invalid SET syntax." << endl;
        fout << "> Error: Invalid SET syntax." << endl;
        return;
    }

    string columnToUpdate = trim(setClause.substr(0, eqPos));   // column to update
    string newValue = trim(setClause.substr(eqPos + 1));
    if (newValue.front() == '\'' && newValue.back() == '\'')
    {
        newValue = newValue.substr(1, newValue.size() - 2); // remove quotes
    }

    string whereClause = trim(statement.substr(wherePos + 5));      // extract statement from where, +5 is skip WHERE'
    eqPos = whereClause.find('=');
    if (eqPos == string::npos)
    {
        cout << "> Error: Invalid WHERE syntax." << endl;
        fout << "> Error: Invalid WHERE syntax." << endl;
        return;
    }

    string conditionColumn = trim(whereClause.substr(0, eqPos));    // which row will be updated
    string conditionValue = trim(whereClause.substr(eqPos + 1));
    if (conditionValue.front() == '\'' && conditionValue.back() == '\'')
    {
        conditionValue = conditionValue.substr(1, conditionValue.size() - 2); // remove quotes
    }

    int updateColIndex = -1, conditionColIndex = -1;  // initialize to -1 means not found yet
    for (int i = 0; i < table.columns.size(); ++i)  // check if the table column match
    {
        if (table.columns[i] == columnToUpdate)
        {
            updateColIndex = i;               // save the index
        }
        if (table.columns[i] == conditionColumn)
        {
            conditionColIndex = i;
        }
    }

    if (updateColIndex == -1 || conditionColIndex == -1)    // still remain -1 means not found
    {
        cout << "> Error: Column does not exist in the table." << endl;
        fout << "> Error: Column does not exist in the table." << endl;
        return;
    }

    for (auto &row : table.rows)
    {
        if (row.data[conditionColIndex] == conditionValue)
        {
            row.data[updateColIndex] = newValue;  // update row
        }
    }

    cout << "> UPDATE " << table.name << " SET " << columnToUpdate << "='" << newValue << "' WHERE " << conditionColumn << "=" << conditionValue << endl;
    fout << "> UPDATE " << table.name << " SET " << columnToUpdate << "='" << newValue << "' WHERE " << conditionColumn << "=" << conditionValue << endl;
}

// Delete Row
void deleteRow(Table &table, const string &line, ofstream &fout)
{
    int wherePos = line.find("WHERE");    // find position of the WHERE keyword

    if (wherePos == string::npos)   // error if WHERE is not found
    {
        cout << "> Error: Invalid DELETE syntax." << endl;
        return;
    }

    string whereClause = trim(line.substr(wherePos + 5));      // extract statement from where, +5 is skip WHERE'
    int eqPos = whereClause.find('=');
    if (eqPos == string::npos)      // if = is not found, where clause is invalid
    {
        cout << "> Error: Invalid WHERE syntax." << endl;
        return;
    }

    string conditionColumn = trim(whereClause.substr(0, eqPos));        // the column name before =
    string conditionValue = trim(whereClause.substr(eqPos + 1));               // the value after =
    if (conditionValue.front() == '\'' && conditionValue.back() == '\'')
    {
        conditionValue = conditionValue.substr(1, conditionValue.size() - 2);             // remove quotes (')
    }

    int conditionColIndex = -1;             // initialize to -1 means not found yet
    for (int i = 0; i < table.columns.size(); ++i)
    {
        if (table.columns[i] == conditionColumn)
        {
            conditionColIndex = i;       //set conditionColIndex to the column index
            break;
        }
    }

    if (conditionColIndex == -1)           // if it is not found, print error
    {
        cout << "> Error: Column '" << conditionColumn << "' does not exist in the table." << endl;
        return;
    }

    for (int i = 0; i < table.rows.size(); )
    {
        if (table.rows[i].data[conditionColIndex] == conditionValue)
        { // String comparison
            table.rows.erase(table.rows.begin() + i);      //delete the row
        }
        else
        {
            ++i;                         // if don't match move to next row
        }
    }
    cout << "> DELETE FROM " << table.name << " WHERE " << conditionColumn << "=" << conditionValue << endl;
    fout << "> DELETE FROM " << table.name << " WHERE " << conditionColumn << "=" << conditionValue << endl;
}

// Process File
void processFile(const string &inputFile, const string &outputFile)
{
    ifstream finput(inputFile);
    ofstream fout(outputFile);
    Table table;
    string line;
    string statement;

    cout << "> CREATE " << outputFile << ";\n> DATABASES;\n";
    fout << "> CREATE " << outputFile << ";\n> DATABASES;\n";
    cout << "C:\\Users\\Documents\\TC1L_G10_A2\\" << inputFile << endl;
    fout << "C:\\Users\\Documents\\TC1L_G10_A2\\" << inputFile << endl;

    if (finput.is_open())    //check the inputFile open
    {
        while (getline(finput, line))    // read the inputFile line by line into line variables
        {
            line = trim(line);  // remove any spaces from line
            if (line.empty()) continue;   // skip the line and continue if the line empty

              //to combine all the multiple into single line statement
            if (statement.empty())
                {
                    statement = line;
                }
            else
                {
                    statement += " " + line;   // add space to ensure the format
                }

            int semicolonPos = statement.find(';');
            while (semicolonPos != string::npos)  // loop when semicolon is found
            {
                string currentStatement = trim(statement.substr(0, semicolonPos));   // extract from start before the semicolon
                statement = trim(statement.substr(semicolonPos + 1));   // extract the rest statement (start from semicolon)

                if (currentStatement.find("CREATE TABLE") == 0)
                {
                    createTable(table, currentStatement, fout);
                }
                else
                {
                    if (currentStatement.find("INSERT INTO") == 0)
                    {
                        insertRow(table, currentStatement, fout);
                    }
                    else
                    {
                        if (currentStatement.find("DELETE FROM") == 0)
                        {
                            deleteRow(table, currentStatement, fout);
                        }
                        else
                        {
                            if (currentStatement.find("SELECT * FROM") == 0)
                            {
                                selectAll(table, fout);
                            }
                            else
                            {
                                if (currentStatement.find("SELECT COUNT(*) FROM") == 0)
                                {
                                    selectCount(table, fout);
                                }
                                else
                                {
                                    if (currentStatement.find("UPDATE") == 0)
                                    {
                                        updateRow(table, currentStatement, fout);
                                    }
                                    else
                                    {
                                        if (currentStatement.find("TABLES") == 0)
                                        {
                                            cout << "> TABLES;\n";
                                            fout << "> TABLES;\n";
                                            cout << table.name << endl;
                                            fout << table.name << endl;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                semicolonPos = statement.find(';');    // find the next semicolon to continue the loop
            }
        }
        finput.close();
    }
    else
    {
        cout << "> Error: Unable to open file " << inputFile << endl;
    }
}
