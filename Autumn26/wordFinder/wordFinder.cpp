#include <iostream>
#include <string>
#include <vector>


bool checkRow(int col, std::string word, std::string line){
    int count = 0;

    while(col < line.size()){

        if(line[col] == word[count]){
            count++;
            col++;

            if(word.size() == count){
                return true;
            }
        }
        else{
            col = -1;
        }
    }

    return false;
}

bool checkCol(int row,int col, std::string word, const std::vector<std::string>& grid){
    int count = 0;

    while(row < grid.size()){
        if(grid[row][col] == word[count]){
            count++;
            row++;
            if(word.size() == count){
                return true;
            }
        }else{
            row = -1;
        }
    }
    return false;

}

void findLetter(std::vector<int>& rows, std::vector<int>& cols, char letter,const std::vector<std::string>& grid){
    rows.clear();
    cols.clear();

    for(int row = 0; row < grid.size();row++){
        for(int col = 0; col < grid[0].size(); col++){
            if(grid[row][col] == letter){
                rows.push_back(row);
                cols.push_back(col);
            }
        }
    }
}

void fillIn(std::vector<std::string>& grid,
            std::string word,
            int row,
            int col,
            int dir)
{
    for(int count = 0; count < word.size(); count++){
        if(dir == 1){
            grid[row + count][col] = word[count];
        }
        else if(dir == 0){
            grid[row][col + count] = word[count];
        }    
    }

}

void createSolution(const std::vector<std::string>& grid,
                    std::vector<std::string>& solved,
                    const std::vector<int>& rows,
                    const std::vector<int>& cols,
                    const std::vector<int>& dir,
                    const std::vector<std::string>& words)
{
    solved.clear();
    std::string line = "";
    for(int row = 0; row < grid.size(); row++){
        for(int col = 0; col < grid[0].size(); col++){
            line = line + "#";
        }
        solved.push_back(line);
        line = "";
    }

    for(int index = 0; index < rows.size(); index++){
        fillIn(solved,words[index],rows[index],cols[index],dir[index]);
    }
}

bool checkLetter(std::string word,const std::vector<int>& rows,const std::vector<int>& cols,
                 std::vector<int>& solRow, std::vector<int>& solCol,std::vector<int>& dir,
                 const std::vector<std::string>& grid)
{
    bool pushed = false;
    for(int i = 0; i < rows.size(); i++){
        if(checkCol(rows[i],cols[i],word,grid)){
            solRow.push_back(rows[i]);
            solCol.push_back(cols[i]);
            dir.push_back(1);
            pushed = true;
        }
        else if(checkRow(cols[i],word,grid[rows[i]])){
            solRow.push_back(rows[i]);
            solCol.push_back(cols[i]);
            dir.push_back(0);
            pushed = true;
        }

    }

    return pushed;
}
void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector<int> rows,cols;
    std::vector<int> solRows,solCols,dir;
    bool pushed = false;

    for(int index = 0; index < words.size(); index++){
        findLetter(rows,cols,words[index][0],grid);

        if(!checkLetter(words[index],rows,cols,solRows,solCols,dir,grid)){
            solRows.push_back(-1);
            solCols.push_back(-1);
            dir.push_back(-1);
            not_found.push_back(words[index]);
        }
    }

    createSolution(grid,solution,solRows,solCols,dir,words);

}

int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkm",
        "zwazzta",
        "dxnqztn",
        "qyueytg",
        "pythtyo"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e###m",
        "##a###a",
        "##n###n",
        "##u###g",
        "##t###o"};

    std::vector<std::string> expected_not_found = {"bot", "cinnamon"};

    if((solution == expected_solution) && (not_found == expected_not_found) ){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}