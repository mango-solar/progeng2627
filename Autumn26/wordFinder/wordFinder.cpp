#include <iostream>
#include <string>
#include <vector>

// searches a row and checks if a word is in that row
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

//searches a column and checks if a word is in that column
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

//searches whole grid for all occurences of a specific character and returns all its occurences rows and columns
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

//fils in the empty solution matrix
//dir is a integer that tells direction row is filled, 1 = col based,0 = row based.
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
    //initialises solution to have same size as the grid with all characters as hashtags
    for(int row = 0; row < grid.size(); row++){
        for(int col = 0; col < grid[0].size(); col++){
            line = line + "#";
        }
        solved.push_back(line);
        line = "";
    }

    //uses fillIn to replace any index thats not -1 on rows or cols as it's equivalent character in the word
    for(int index = 0; index < rows.size(); index++){
        fillIn(solved,words[index],rows[index],cols[index],dir[index]);
    }
}

//Checks starting letter of the instance of a word from row and col vectors
//if words is in the grid return true else return false
bool checkLetter(std::string word,const std::vector<int>& rows,const std::vector<int>& cols,
                 std::vector<int>& solRow, std::vector<int>& solCol,std::vector<int>& dir,
                 const std::vector<std::string>& grid)
{
    bool pushed = false;
    
    //for each index of the first letter of a word, it uses check col and check row to find if its in the grid.
    //dir is vector that tells you if the word is in a row or col so it's easier to fill it in in the solution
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

    //first searches for all occurences of the first letter of each word on the board using find letter
    //which is then returned to rows and cols
    for(int index = 0; index < words.size(); index++){
        findLetter(rows,cols,words[index][0],grid);

        //If the word isn't int the grid then set row,column and dir solutions to -1 and add it to not found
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
        "dxnqztt",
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
        "##n####",
        "##u###g",
        "##t###o"};

    std::vector<std::string> expected_not_found = {"bot","mango", "cinnamon"};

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