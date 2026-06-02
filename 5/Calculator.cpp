#include "Calculator.h"
#include <iostream>
using namespace std;
void Calculator::showOperator()
{
    cout << "\n【支持运算符】：+ 加法  - 减法  * 乘法  / 除法  % 取模\n" << endl;
	}
	double Calculator::calculate(double a, double b, char op)
	{
	    cout << "==================== 计算器 =====================" << endl;
		    double result = 0.0;
			    bool flag = true;
				    switch (op)
					   {
					    case '+':
						result = a + b;
						break;
					    case '-':
						result = a - b;
						break;
						case '*':
						result = a * b;
						break;
						case '/':
						if (b == 0)
					   {
						cout << " 运算错误：除数不能为 0！" << endl;
						flag = false;
					   }
						else
					   {
					    result = a / b;
				       }
						break;
						case '%':
						if ((int)a != a || (int)b != b)
				       {
						cout << " 运算错误：取模运算仅支持整数！" << endl;
					    flag = false;
		               }
						else if (b == 0)
					   {
						cout << " 运算错误：取模运算除数不能为 0！" << endl;
						flag = false;
		               }
					    else
                       {
					    result = (int)a % (int)b;
				       }
	                    break;
					    default:
						cout << " 运算错误：输入了非法运算符！" << endl;
						flag = false;
						break;
					   } 
						if (flag)
					   {
						cout << "运算表达式：" << a << " " << op << " " << b << endl;
						cout << "运算结果：" << result << endl;
					   }
						cout << "==================================================" << endl;
						return result;
					   }


