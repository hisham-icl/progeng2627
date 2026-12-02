#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <vector>

std::string reverse(std::string in_v){
    std::vector <char> out_v_rev;
    for (int i = in_v.size()-1; i > -1; i--){
        out_v_rev.push_back(in_v[i]);
    }
    std::string s(out_v_rev.begin(),out_v_rev.end());
    return s;
}
std::string get_col(std::vector <std::string> grid, int c){
    std::vector <char> out_v_col;
    for (int i = 0; i < grid.size();i++){
        out_v_col.push_back((grid[i])[c]);
    }
    std::string s(out_v_col.begin(),out_v_col.end());
    return s;
    
}
bool is_there(std::string word, std::string rc, std::vector<int>& output_catcher){
    int n = rc.size();
    int len = word.size();
    std::string back = reverse(word);
    output_catcher.clear();

    for (int i = 0; i + len <= n; i++){
        bool fwd = true;
        bool bwd = true;
        for (int j = 0; j < len; j++){
            if (rc[i + j] != word[j]) fwd = false;
            if (rc[i + j] != back[j]) bwd = false;
        }
        if (fwd){
            output_catcher.push_back(i);            // start
            output_catcher.push_back(i + len - 1);  // end
            return true;
        }
        if (bwd){
            output_catcher.push_back(i + len - 1); 
            output_catcher.push_back(i);        
            return true;
        }
    }
    return false;
}
void find_words(
    const std::vector<std::string>& grid, 
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    std::vector <int> output_catcher;
    solution = grid;
    for (std::string& r : solution){
        for (char& c : r){
            c = '#';
        }
    }
    std::vector <std::string> col_grid;
    for (int idx = 0; idx < grid[0].size();idx++){
        col_grid.push_back(get_col(grid,idx));
    }
    for (std::string word : words){
        bool flag = false;
        int r_idx= 0;
        for (std::string row : grid){
            
            if(is_there(word,row,output_catcher)){
                flag = true;
                if (output_catcher[0]>output_catcher[1]){
                    for (int i = output_catcher[0]; i >= output_catcher[1] ; i--){
                        solution[r_idx][i] = grid[r_idx][i];

                    }
                }
                else {
                    for (int i = output_catcher[0]; i <= output_catcher[1] ; i++){
                        solution[r_idx][i] = grid[r_idx][i];
                    }
                }
                
            }
            r_idx++;
        }
        int c_idx = 0;
        for (std::string col : col_grid){
            
            if(is_there(word,col,output_catcher)){
                flag = true;
                if (output_catcher[0]>output_catcher[1]){
                    for (int i = output_catcher[0]; i >= output_catcher[1] ; i--){
                        solution[i][c_idx] = grid[i][c_idx];
                    }
                }
                else {
                    for (int i = output_catcher[0]; i <= output_catcher[1] ; i++){
                        solution[i][c_idx] = grid[i][c_idx];
                    }
                }
                
            }
            c_idx++;
        }
        if (!flag){
            not_found.push_back(word);
        }

    }

}
int main(){

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found); 

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if( (solution == expected_solution) && (not_found == expected_not_found) ){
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