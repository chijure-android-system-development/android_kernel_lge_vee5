#!/sbin/sh
#
# flash_kernel.sh — LG-E450g (vee5ss / MT6575)
#
# El kernel de Android vive en /dev/bootimg (Android boot.img format,
# con el kernel envuelto en header MTK dentro del boot.img).
#
# Parámetros del boot.img stock:
#   base=0x10000000  kernel_offset=0x00008000  ramdisk_offset=0x01000000
#   tags_offset=0x00000100  pagesize=2048
#   cmdline vacío (LK provee el cmdline completo en boot time)
#
cd /tmp/

# Leer bootimg completo (6 MB = 0x600000, partición confirmada por /proc/dumchar_info)
./busybox dd if=/dev/bootimg of=./bootimg.img bs=4096 count=1536

# Desempaquetar para obtener el ramdisk original
./unpackbootimg -i /tmp/bootimg.img

# Reempaquetar con el nuevo kernel (MTK-wrapped zImage)
./mkbootimg \
    --kernel         /tmp/zImage \
    --ramdisk        /tmp/bootimg.img-ramdisk.gz \
    --base           0x10000000 \
    --kernel_offset  0x00008000 \
    --ramdisk_offset 0x01000000 \
    --tags_offset    0x00000100 \
    --pagesize       2048 \
    --output         /tmp/new_bootimg.img

# Flashear de vuelta
./busybox dd if=/tmp/new_bootimg.img of=/dev/bootimg bs=4096
