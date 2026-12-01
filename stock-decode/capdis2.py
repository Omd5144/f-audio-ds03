import sys
from capstone import *
data=open('/home/hatch/workspace/kh-fw/DS03_FIRMWARE.BIN','rb').read()
md=Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail=False
def dis(start,end):
    for ins in md.disasm(data[start:end],start):
        print(f"{ins.address:05x}: {ins.mnemonic:8} {ins.op_str}")
if __name__=='__main__':
    dis(int(sys.argv[1],16), int(sys.argv[2],16))
