
#include "CliController.h"
#include "LookupTableManager.h"


int main(int argc, char **argv)
{
    CliController controller;
    if(!controller.EncryptionOrObfuscation()) return -1;
    if (!controller.UserAlgorithmChoice())    return -1;
    if (!controller.UserInputQuestion())      return -1;

 	return 0;
}