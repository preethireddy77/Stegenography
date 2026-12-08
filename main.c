
#include <iostream>
#include <cstring>
#include "encode.h"
#include "decode.h"
#include "types.h"

using namespace std;

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Invalid arguments" << endl;
        return e_failure;
    }

    if (check_operation_type(argv[1]) == e_encode)
    {
        EncodeInfo encInfo;

        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            cout << "Invalid" << endl;
            return e_failure;
        }
        else
        {
            if (do_encoding(&encInfo) == e_success)
            {
                cout << "All Data Encoded successfully" << endl;
            }
            else
            {
                cout << "All data not Encoded successfully" << endl;
                return e_failure;
            }
        }

        return e_success;
    }
    else if (check_operation_type(argv[1]) == e_decode)
    {
        DecodeInfo decInfo;

        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            cout << "Invalid" << endl;
            return e_failure;
        }
        else
        {
            if (do_decoding(&decInfo) == e_success)
            {
                cout << "All Data Decoded successfully" << endl;
            }
            else
            {
                cout << "All data not Decoded successfully" << endl;
                return e_failure;
            }
        }

        return e_success;
    }
    else
    {
        cout << "Unsupported operation" << endl;
        return e_failure;
    }
}

OperationType check_operation_type(char *symbol)
{
    if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
