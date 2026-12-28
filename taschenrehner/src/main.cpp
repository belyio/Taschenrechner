#include <iostream>
#include <cctype>


using namespace std;

bool error = false;


// считаем примерное количество строк которое нам нужно для выдачи приоритетов
int lineCounter(string input){
    int count = 0;
    
    while(true){
        
        if(input[count] != '\0'){
            count++;
        }else{
            break;
        }
        
    }

    return count;
}

int sorter(int priority, string input, string example[][2])
{
    int i = 0; // счетчик для прохода по строке input
    int j = 0; // счетчик для прохода по массиву example
    bool incorrectPriority = false;
    
    if(input[0]=='*' || input[0] =='/'){
        cout<< endl << "Ошибка ввода!!! Использован недопустимый оператор!  " << input[0] << endl;
    }
    while(true){

  
        if(input[i] == ' '){
            cout<< endl << "Ошибка синтаксиса! использован пробел!"<< endl;
        }
        
        

        //если такая скобка ( то увеличиваем приоритет +2
        if(input[i] == '('){
            if(input[i+1] == '*' || input[i+1] == '/'){
                cout << endl << "Ошибка ввода!!! после скобки использован недопустимый оператор!  " << input[i+1]<<endl;
            }
            if(isdigit(input[i-1])){
                j++;
                example[j][0] = '*';
                example[j][1] = '2' + priority;
                //cout << example[j][0] << " " << example[j][1] << endl;// отладочный вывод
                j++;
            }
            if(isdigit(input[i+1])){
                priority += 2;
            }else{
                incorrectPriority = true;
            }

            i++;
        }
        if(input[i] == ')'){// если закрывающая скобка, то уменьшаем приоритет
            if(!isdigit(input[i-1])){
                cout << endl << "Ошибка ввода!!! Введен оператор перед скобкой!   " << input[i-2]<< input[i-1]<<input[i]<<endl;
                error = true;
                return 1;
            }
            priority-= 2;
            if(isdigit(input[i+1])){
                j++;
                example[j][0] = '*';
                example[j][1] = '2' + priority;
                j++;
                //cout<< example[j][0] <<" " <<example[j][1]<<endl;// отладочный вывод
            }
            i++;
        }
        // если встречаем знак операции, то записываем его в массив example и увеличиваем счетчик j
        if(input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/'){
            j++;

            //проверка на потворящиеся знаки умножения и деления
            if(input[i]== '*' || input[i] == '/'){
                example[j][0] = input[i];
                example[j][1] = '2' + priority;

                if(input[i-1] == input[i] || input[i] == input[i+1]){
                    cout<< endl<< "Неверный синтаксис!!! Вы ввели два  недопустимых оператора подряд!!!"<< endl;
                    error = true;
                    return 1;
                }
            }


            if(input[i] == '+'){
                if(isdigit(input[i+1])){
                    example[j][0]='+';
                    example[j][1] = '1' + priority;
                }else{
                    if(input[i+1]== '('){
                        example[j][0] = '+';
                        example[j][1] = '1' + priority;
                         
                    }
                    if(input[i+1] == '+'){
                        example[j][0] = '+';
                        example[j][1] = '1' + priority;
                        i++;
                    }
                    if(input[i+1] == '-'){
                        example[j][0] = '-';
                        example[j][1] = '1' + priority;
                        i++;
                    }
                }
            }
            if(input[i] == '-'){
                if(isdigit(input[i+1])){
                    example[j][0]='-';
                    example[j][1] = '1' + priority;
                }else{
                    if(input[i+1] == '+'){
                        example[j][0] = '-';
                        example[j][1] = '1' + priority;
                        i++;
                    }
                    if(input[i+1] == '-'){
                        example[j][0] = '+';
                        example[j][1] = '1' + priority;
                        i++;
                    }
                }

            }
          
            //cout << example[j][0] << " " << example[j][1] << endl;// отладочный вывод
        
            if(isdigit(input[i+1]) || input[i+1] == '('){
                j++;
            }
             if(incorrectPriority == true){
                if(isdigit(input[i+1]))
                {
                    incorrectPriority = false;
                    priority+=2;
                }

            }
            i++;
        }
        // если встречаем цифру, то записываем ее в массив example и увеличиваем счетчик j
        if(isdigit(input[i])){
            example[j][0] += input[i];
            example[j][1] = "number";
            //cout << example[j][0] << " " << example[j][1] << endl;//отладочный вывод
            i++;
        }
        if(input[i] == '\0'){
            if(!isdigit(input[i-1]) &&  input[i-1] != '(' && input[i-1] != ')'){
                cout << endl << "Ошибка ввода!!! последний символ это оператор!  " << input[i-1]<<endl;
                error = true;
                return 1;
            }
            break;
        }
        if(input[i] == '='){
            if(!isdigit(input[i-1])){
                cout << endl << "Ошибка ввода!!! последний символ это оператор!  " << input[i-1]<<endl;
                error = true;
                return 1;
            }
            break;
        }
    }
    return 0;
}


//функция для получения адреса с ячейкой высшего приоритета
int highInput(string example[][2], int countInput){
    int highPriority;
    highPriority=-1;

    
        for(int a = 0; a< countInput; a++){

            
            if(example[a][1]=="number" || example[a][1]== "0" || example[a][1].empty()){
                //cout<<endl<<"Это число!";
                continue;
            }else{
               
                if(highPriority!=-1){
                    if(example[a][1] != "" && example[highPriority][1] != ""){
                        if(stoi(example[a][1]) > stoi(example[highPriority][1])){
                            highPriority = a;
                        }
                    }
                    
                }else{
                    highPriority=a;
                }

            }
        }
    return highPriority;

}


//используется для вывода массива для отладочных целей
int outputArray(string example[][2], int countInput){
    
    int i = 0;
    while(i<countInput){
        if(example[i][0].empty()){
            break;
        }
        cout << example[i][0] << " " << example[i][1] << endl;
        i++;
        

    }
    return 0;
}


int endCalculation(string example[][2], int countInput){
    int lastnum;
    lastnum = 0;

    
        for(int a = 0; a< countInput; a++){

            
            if(example[a][1]=="number"){
                lastnum++;

            }
        }
    return lastnum;
}


int previousNumber(string example[][2], int highPriority){
    
    int i = highPriority;
    i--;
    while(i>=0){
        if(example[i][1] == "number")
        {
            return i;
        }
        i--;
        

    }
    return 0;
    
}

int nextNumber(string example[][2], int countInput, int highPriority){

    int i = highPriority;
    i++;
    while(i<countInput){
        if(example[i][1] == "number")
        {
            return i;
        }
        i++;
        

    }
    return 0;
}


int answer(string example[][2], int countInput){
    int ans;
    ans = 0;

    
        for(int a = 0; a< countInput; a++){

            
            if(example[a][1]=="number"){
                ans = a;

            }
        }
    return ans;

}

int main()
{


    int priority; // приоритет операции
    int countInput;
    priority = 0;
  

    // Ввод числовой строки
    string input;

    cout << "Добро пожаловать, введите ваш пример. \nПросьба не использовать пробел!!!"<< endl << endl;
    cin >> input;


    countInput = lineCounter(input);
    
    string example[countInput][2]; 



    // передидыавю все в другой массив и сразу задаю приоритеты, также присутствует проверка на валидность
    sorter(priority, input, example);


    if(error==true){
        return 1;
    }



    //outputArray(example, countInput);
    int prevNum;
    int nextNum;
    int highPriority;

    while(endCalculation(example, countInput)>1){
     
        highPriority = highInput(example, countInput);
        prevNum = previousNumber(example, highPriority);
        nextNum = nextNumber(example, countInput, highPriority);
        if(example[highPriority][0][0] != '\0'){
            switch(example[highPriority][0][0]){
                case '+': 
                    example[highPriority][0] = to_string(stoi(example[prevNum][0]) + stoi(example[nextNum][0]));
                    example[highPriority][1] = "number";
                    example[prevNum][0] = "NULL";
                    example[prevNum][1] = "0";
                    example[nextNum][0] = "NULL";
                    example[nextNum][1] = "0";
                break;
                case '-': 
                    example[highPriority][0] = to_string(stoi(example[prevNum][0]) - stoi(example[nextNum][0]));
                    example[highPriority][1] = "number";
                    example[prevNum][0] = "NULL";
                    example[prevNum][1] = "0";
                    example[nextNum][0] = "NULL";
                    example[nextNum][1] = "0";
                    break;
                case '*': 
                    example[highPriority][0] = to_string(stoi(example[prevNum][0]) * stoi(example[nextNum][0]));
                    example[highPriority][1] = "number";
                    example[prevNum][0] = "NULL";
                    example[prevNum][1] = "0";
                    example[nextNum][0] = "NULL";
                    example[nextNum][1] = "0";
                break;
                case '/': 
                    example[highPriority][0] = to_string(stoi(example[prevNum][0]) / stoi(example[nextNum][0]));
                    example[highPriority][1] = "number";
                    example[prevNum][0] = "NULL";
                    example[prevNum][1] = "0";
                    example[nextNum][0] = "NULL";
                    example[nextNum][1] = "0";
                break;
 
            }
            
        }

    }

    //outputArray(example, countInput);
    
    //cout<<endl<<"Ячейка с самым высоким приоритетом находится под номером - " << highPriority+1<<endl;
    


   
    cout<<endl<<endl << "Ответ: "<< example[answer(example, countInput)][0] << endl;


    
    return 0;
}
