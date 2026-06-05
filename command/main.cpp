#include <iostream>
#include "CommandRecognizer.h"
int main()
{
    CommandRecognizer cr;
    string in = cr.listen();
    string res = cr.recognize(in);
    cout << "识别结果：" << res << endl;
    return 0;
}
