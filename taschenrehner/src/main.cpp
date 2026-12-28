#include <iostream>
#include <cctype>


using namespace std;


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
           
            example[j][0] = input[i];
            if(input[i] == '+' || input[i] == '-'){
                example[j][1] = '1' + priority;
            } else {
                example[j][1] = '2' + priority;

            }
            //cout << example[j][0] << " " << example[j][1] << endl;// отладочный вывод
            if(isdigit(input[i+1])){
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
                return 1;
            }
            break;
        }
        if(input[i] == '='){
            if(!isdigit(input[i-1])){
                cout << endl << "Ошибка ввода!!! последний символ это оператор!  " << input[i-1]<<endl;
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

            
            if(example[a][1]=="number"){
                //cout<<endl<<"Это число!";
                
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
    
    string example[countInput+1][2]; 



    // передидыавю все в другой массив и сразу задаю приоритеты, также присутствует проверка на валидность
    sorter(priority, input, example);




/*
    int i = 0;
    while(true){
        if(example[i][0] == ""){
            break;
        }
        cout << example[i][0] << " " << example[i][1] << endl;
        i++;

    }*/

    int highPriority = highInput(example, countInput);
    

    
   
    cout<<endl<<highPriority<<endl;
    



    cout<<endl<<endl << "завершено" << endl;



    return 0;
}
