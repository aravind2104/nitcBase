#include "Buffer/StaticBuffer.h"
#include "Cache/OpenRelTable.h"
#include "Disk_Class/Disk.h"
#include "FrontendInterface/FrontendInterface.h"
#include <iostream>
#include <cstring>
#include <iomanip>

int main(int argc, char *argv[]) {
  Disk disk_run;

  unsigned char buffer[BLOCK_SIZE];
  Disk::readBlock(buffer, 7000);
  char message[] = "hello\n";
  memcpy(buffer + 20, message, 7);
  Disk::writeBlock(buffer, 7000);

  unsigned char buffer2[BLOCK_SIZE];
  char message2[7];
  Disk::readBlock(buffer2, 7000);
  memcpy(message2, buffer2 + 20, 7);
  std::cout << message2;


  std::cout << "\n\n=== BLOCK ALLOCATION MAPS (Blocks 0-3) ===\n";

  for (int bamBlock = 0; bamBlock < 4; bamBlock++) {
    unsigned char bamBuffer[BLOCK_SIZE];

    Disk::readBlock(bamBuffer, bamBlock);

    std::cout << "\nBAM Block " << bamBlock << ":\n";

    for (int i = 0; i < 6; i++) {
      int diskBlock = bamBlock * BLOCK_SIZE + i;

      std::cout << "Disk Block "
                << std::setw(4) << diskBlock
                << " -> "
                << (int)bamBuffer[i]
                << '\n';
    }
  }

  // --------- Added code ends here ---------

  return 0;
}