.SUFFIXES: .c .o

# CUSTOMIZE THIS
LINUX_SRC = /usr/src/linux

GCC = gcc

# END CUSTOMIZE 
INCLUDE = -Iinclude -I$(LINUX_SRC)/include

CFLAGS = -g -c -O -Wall -Wunused $(INCLUDE) -D__KERNEL__ -DMODULE -fno-strict-aliasing
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

SRCS = sniff.c packet_monitor.c

ALL: sniff gpi

sniff:	packet_monitor.o sniff.o
	ld -m elf_i386 -r -o gst.o packet_monitor.o sniff.o

gpi: 	get_packet_info.o
	gcc -o gpi $(INCLUDE) get_packet_info.c

.c.o:
	$(COMPILE.c) $<

clean: FORCE
	$(RM) *.o core gpi

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	

sniff.o: /usr/src/linux/include/linux/types.h
sniff.o: /usr/src/linux/include/linux/config.h
sniff.o: /usr/src/linux/include/linux/autoconf.h
sniff.o: /usr/src/linux/include/linux/posix_types.h
sniff.o: /usr/src/linux/include/linux/stddef.h
sniff.o: /usr/src/linux/include/asm/posix_types.h
sniff.o: /usr/src/linux/include/asm/types.h
sniff.o: /usr/src/linux/include/linux/time.h
sniff.o: /usr/src/linux/include/asm/param.h
sniff.o: /usr/src/linux/include/linux/malloc.h
sniff.o: /usr/src/linux/include/linux/slab.h
sniff.o: /usr/src/linux/include/linux/mm.h
sniff.o: /usr/src/linux/include/linux/sched.h
sniff.o: /usr/src/linux/include/linux/binfmts.h
sniff.o: /usr/src/linux/include/linux/ptrace.h
sniff.o: /usr/src/linux/include/asm/ptrace.h
sniff.o: /usr/src/linux/include/linux/capability.h
sniff.o: /usr/src/linux/include/linux/fs.h
sniff.o: /usr/src/linux/include/linux/linkage.h
sniff.o: /usr/src/linux/include/linux/limits.h
sniff.o: /usr/src/linux/include/linux/wait.h
sniff.o: /usr/src/linux/include/linux/kernel.h
sniff.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
sniff.o: /usr/src/linux/include/linux/list.h
sniff.o: /usr/src/linux/include/linux/spinlock.h
sniff.o: /usr/src/linux/include/asm/spinlock.h
sniff.o: /usr/src/linux/include/asm/atomic.h
sniff.o: /usr/src/linux/include/asm/rwlock.h
sniff.o: /usr/src/linux/include/asm/page.h
sniff.o: /usr/src/linux/include/asm/processor.h
sniff.o: /usr/src/linux/include/asm/vm86.h
sniff.o: /usr/src/linux/include/asm/math_emu.h
sniff.o: /usr/src/linux/include/asm/sigcontext.h
sniff.o: /usr/src/linux/include/asm/segment.h
sniff.o: /usr/src/linux/include/asm/cpufeature.h
sniff.o: /usr/src/linux/include/linux/threads.h
sniff.o: /usr/src/linux/include/linux/vfs.h
sniff.o: /usr/src/linux/include/asm/statfs.h
sniff.o: /usr/src/linux/include/linux/net.h
sniff.o: /usr/src/linux/include/linux/socket.h
sniff.o: /usr/src/linux/include/asm/socket.h
sniff.o: /usr/src/linux/include/asm/sockios.h
sniff.o: /usr/src/linux/include/linux/sockios.h
sniff.o: /usr/src/linux/include/linux/uio.h
sniff.o: /usr/src/linux/include/linux/kdev_t.h
sniff.o: /usr/src/linux/include/linux/ioctl.h
sniff.o: /usr/src/linux/include/asm/ioctl.h
sniff.o: /usr/src/linux/include/linux/dcache.h
sniff.o: /usr/src/linux/include/linux/mount.h
sniff.o: /usr/src/linux/include/linux/stat.h
sniff.o: /usr/src/linux/include/asm/stat.h
sniff.o: /usr/src/linux/include/linux/cache.h
sniff.o: /usr/src/linux/include/asm/cache.h
sniff.o: /usr/src/linux/include/linux/string.h
sniff.o: /usr/src/linux/include/asm/string.h
sniff.o: /usr/src/linux/include/asm/bitops.h
sniff.o: /usr/src/linux/include/asm/semaphore.h
sniff.o: /usr/src/linux/include/asm/system.h
sniff.o: /usr/src/linux/include/linux/bitops.h
sniff.o: /usr/src/linux/include/linux/rwsem.h
sniff.o: /usr/src/linux/include/asm/rwsem.h
sniff.o: /usr/src/linux/include/asm/byteorder.h
sniff.o: /usr/src/linux/include/linux/byteorder/little_endian.h
sniff.o: /usr/src/linux/include/linux/byteorder/swab.h
sniff.o: /usr/src/linux/include/linux/byteorder/generic.h
sniff.o: /usr/src/linux/include/linux/pipe_fs_i.h
sniff.o: /usr/src/linux/include/linux/minix_fs_i.h
sniff.o: /usr/src/linux/include/linux/ext2_fs_i.h
sniff.o: /usr/src/linux/include/linux/hpfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/ntfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/msdos_fs_i.h
sniff.o: /usr/src/linux/include/linux/umsdos_fs_i.h
sniff.o: /usr/src/linux/include/linux/iso_fs_i.h
sniff.o: /usr/src/linux/include/linux/nfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/nfs.h
sniff.o: /usr/src/linux/include/linux/sunrpc/msg_prot.h
sniff.o: /usr/src/linux/include/linux/sysv_fs_i.h
sniff.o: /usr/src/linux/include/linux/affs_fs_i.h
sniff.o: /usr/src/linux/include/linux/a.out.h
sniff.o: /usr/src/linux/include/asm/a.out.h
sniff.o: /usr/src/linux/include/linux/ufs_fs_i.h
sniff.o: /usr/src/linux/include/linux/efs_fs_i.h
sniff.o: /usr/src/linux/include/linux/coda_fs_i.h
sniff.o: /usr/src/linux/include/linux/coda.h
sniff.o: /usr/src/linux/include/linux/romfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/shmem_fs.h
sniff.o: /usr/src/linux/include/linux/smb_fs_i.h
sniff.o: /usr/src/linux/include/linux/hfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/adfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/qnx4_fs_i.h
sniff.o: /usr/src/linux/include/linux/qnxtypes.h
sniff.o: /usr/src/linux/include/linux/reiserfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/bfs_fs_i.h
sniff.o: /usr/src/linux/include/linux/udf_fs_i.h
sniff.o: /usr/src/linux/include/linux/ncp_fs_i.h
sniff.o: /usr/src/linux/include/linux/proc_fs_i.h
sniff.o: /usr/src/linux/include/linux/usbdev_fs_i.h
sniff.o: /usr/src/linux/include/linux/quota.h
sniff.o: /usr/src/linux/include/linux/errno.h
sniff.o: /usr/src/linux/include/asm/errno.h
sniff.o: /usr/src/linux/include/linux/fcntl.h
sniff.o: /usr/src/linux/include/asm/fcntl.h
sniff.o: /usr/src/linux/include/linux/minix_fs_sb.h
sniff.o: /usr/src/linux/include/linux/ext2_fs_sb.h
sniff.o: /usr/src/linux/include/linux/hpfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/ntfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/msdos_fs_sb.h
sniff.o: /usr/src/linux/include/linux/fat_cvf.h
sniff.o: /usr/src/linux/include/linux/iso_fs_sb.h
sniff.o: /usr/src/linux/include/linux/nfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/sysv_fs_sb.h
sniff.o: /usr/src/linux/include/linux/affs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/ufs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/ufs_fs.h
sniff.o: /usr/src/linux/include/linux/efs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/romfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/smb_fs_sb.h
sniff.o: /usr/src/linux/include/linux/smb.h
sniff.o: /usr/src/linux/include/linux/hfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/adfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/qnx4_fs_sb.h
sniff.o: /usr/src/linux/include/linux/qnx4_fs.h
sniff.o: /usr/src/linux/include/linux/reiserfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/tqueue.h
sniff.o: /usr/src/linux/include/linux/bfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/udf_fs_sb.h
sniff.o: /usr/src/linux/include/linux/version.h
sniff.o: /usr/src/linux/include/linux/ncp_fs_sb.h
sniff.o: /usr/src/linux/include/linux/ncp_mount.h
sniff.o: /usr/src/linux/include/linux/ncp.h
sniff.o: /usr/src/linux/include/linux/usbdev_fs_sb.h
sniff.o: /usr/src/linux/include/linux/cramfs_fs_sb.h
sniff.o: /usr/src/linux/include/linux/personality.h
sniff.o: /usr/src/linux/include/asm/current.h
sniff.o: /usr/src/linux/include/linux/times.h
sniff.o: /usr/src/linux/include/linux/timex.h
sniff.o: /usr/src/linux/include/asm/timex.h /usr/src/linux/include/asm/msr.h
sniff.o: /usr/src/linux/include/asm/mmu.h /usr/src/linux/include/linux/smp.h
sniff.o: /usr/src/linux/include/asm/smp.h /usr/src/linux/include/asm/fixmap.h
sniff.o: /usr/src/linux/include/asm/apicdef.h
sniff.o: /usr/src/linux/include/asm/mpspec.h
sniff.o: /usr/src/linux/include/asm/io_apic.h
sniff.o: /usr/src/linux/include/asm/apic.h /usr/src/linux/include/linux/tty.h
sniff.o: /usr/src/linux/include/linux/major.h
sniff.o: /usr/src/linux/include/linux/termios.h
sniff.o: /usr/src/linux/include/asm/termios.h
sniff.o: /usr/src/linux/include/asm/termbits.h
sniff.o: /usr/src/linux/include/asm/ioctls.h
sniff.o: /usr/src/linux/include/linux/tty_driver.h
sniff.o: /usr/src/linux/include/linux/tty_ldisc.h
sniff.o: /usr/src/linux/include/linux/sem.h
sniff.o: /usr/src/linux/include/linux/ipc.h
sniff.o: /usr/src/linux/include/asm/ipcbuf.h
sniff.o: /usr/src/linux/include/asm/sembuf.h
sniff.o: /usr/src/linux/include/linux/signal.h
sniff.o: /usr/src/linux/include/asm/signal.h
sniff.o: /usr/src/linux/include/asm/siginfo.h
sniff.o: /usr/src/linux/include/linux/securebits.h
sniff.o: /usr/src/linux/include/linux/fs_struct.h
sniff.o: /usr/src/linux/include/linux/param.h
sniff.o: /usr/src/linux/include/linux/resource.h
sniff.o: /usr/src/linux/include/asm/resource.h
sniff.o: /usr/src/linux/include/linux/timer.h
sniff.o: /usr/src/linux/include/linux/mmzone.h
sniff.o: /usr/src/linux/include/linux/swap.h
sniff.o: /usr/src/linux/include/asm/pgtable.h
sniff.o: /usr/src/linux/include/asm/pgtable-2level.h
sniff.o: /usr/src/linux/include/linux/vmalloc.h
sniff.o: /usr/src/linux/include/linux/module.h
sniff.o: /usr/src/linux/include/linux/netfilter.h
sniff.o: /usr/src/linux/include/linux/init.h
sniff.o: /usr/src/linux/include/linux/skbuff.h
sniff.o: /usr/src/linux/include/linux/highmem.h
sniff.o: /usr/src/linux/include/asm/pgalloc.h
sniff.o: /usr/src/linux/include/linux/if.h
sniff.o: /usr/src/linux/include/linux/netfilter_ipv4.h
sniff.o: /usr/src/linux/include/linux/in.h /usr/src/linux/include/linux/ip.h
sniff.o: /usr/src/linux/include/net/ip.h
sniff.o: /usr/src/linux/include/linux/netdevice.h
sniff.o: /usr/src/linux/include/linux/if_ether.h
sniff.o: /usr/src/linux/include/linux/if_packet.h
sniff.o: /usr/src/linux/include/linux/interrupt.h
sniff.o: /usr/src/linux/include/asm/hardirq.h
sniff.o: /usr/src/linux/include/linux/irq.h /usr/src/linux/include/asm/irq.h
sniff.o: /usr/src/linux/include/asm/hw_irq.h
sniff.o: /usr/src/linux/include/linux/irq_cpustat.h
sniff.o: /usr/src/linux/include/asm/softirq.h
sniff.o: /usr/src/linux/include/linux/notifier.h
sniff.o: /usr/src/linux/include/linux/inetdevice.h
sniff.o: /usr/src/linux/include/linux/in_route.h
sniff.o: /usr/src/linux/include/net/route.h /usr/src/linux/include/net/dst.h
sniff.o: /usr/src/linux/include/net/neighbour.h
sniff.o: /usr/src/linux/include/net/inetpeer.h
sniff.o: /usr/src/linux/include/linux/rtnetlink.h
sniff.o: /usr/src/linux/include/linux/netlink.h
sniff.o: /usr/src/linux/include/linux/route.h
sniff.o: /usr/src/linux/include/net/arp.h
sniff.o: /usr/src/linux/include/linux/if_arp.h
sniff.o: /usr/src/linux/include/net/snmp.h /usr/src/linux/include/net/sock.h
sniff.o: /usr/src/linux/include/linux/icmp.h
sniff.o: /usr/src/linux/include/linux/tcp.h
sniff.o: /usr/src/linux/include/net/protocol.h
sniff.o: /usr/src/linux/include/linux/in6.h
sniff.o: /usr/src/linux/include/linux/filter.h
sniff.o: /usr/src/linux/include/linux/udp.h /usr/include/sys/syscall.h
sniff.o: /usr/src/linux/include/asm/unistd.h /usr/include/bits/syscall.h
sniff.o: /usr/src/linux/include/linux/unistd.h /usr/include/endian.h
sniff.o: /usr/include/features.h /usr/include/sys/cdefs.h
sniff.o: /usr/include/gnu/stubs.h /usr/include/bits/endian.h
sniff.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
sniff.o: /usr/include/bits/types.h
sniff.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
sniff.o: /usr/include/bits/confname.h
sniff.o: /usr/src/linux/include/linux/devfs_fs_kernel.h
sniff.o: /usr/src/linux/include/linux/locks.h
sniff.o: /usr/src/linux/include/linux/pagemap.h
sniff.o: /usr/src/linux/include/asm/uaccess.h include/sniff.h
packet_monitor.o: /usr/src/linux/include/linux/time.h
packet_monitor.o: /usr/src/linux/include/asm/param.h
packet_monitor.o: /usr/src/linux/include/linux/types.h
packet_monitor.o: /usr/src/linux/include/linux/config.h
packet_monitor.o: /usr/src/linux/include/linux/autoconf.h
packet_monitor.o: /usr/src/linux/include/linux/posix_types.h
packet_monitor.o: /usr/src/linux/include/linux/stddef.h
packet_monitor.o: /usr/src/linux/include/asm/posix_types.h
packet_monitor.o: /usr/src/linux/include/asm/types.h
packet_monitor.o: /usr/src/linux/include/linux/slab.h
packet_monitor.o: /usr/src/linux/include/linux/mm.h
packet_monitor.o: /usr/src/linux/include/linux/sched.h
packet_monitor.o: /usr/src/linux/include/linux/binfmts.h
packet_monitor.o: /usr/src/linux/include/linux/ptrace.h
packet_monitor.o: /usr/src/linux/include/asm/ptrace.h
packet_monitor.o: /usr/src/linux/include/linux/capability.h
packet_monitor.o: /usr/src/linux/include/linux/fs.h
packet_monitor.o: /usr/src/linux/include/linux/linkage.h
packet_monitor.o: /usr/src/linux/include/linux/limits.h
packet_monitor.o: /usr/src/linux/include/linux/wait.h
packet_monitor.o: /usr/src/linux/include/linux/kernel.h
packet_monitor.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stdarg.h
packet_monitor.o: /usr/src/linux/include/linux/list.h
packet_monitor.o: /usr/src/linux/include/linux/spinlock.h
packet_monitor.o: /usr/src/linux/include/asm/spinlock.h
packet_monitor.o: /usr/src/linux/include/asm/atomic.h
packet_monitor.o: /usr/src/linux/include/asm/rwlock.h
packet_monitor.o: /usr/src/linux/include/asm/page.h
packet_monitor.o: /usr/src/linux/include/asm/processor.h
packet_monitor.o: /usr/src/linux/include/asm/vm86.h
packet_monitor.o: /usr/src/linux/include/asm/math_emu.h
packet_monitor.o: /usr/src/linux/include/asm/sigcontext.h
packet_monitor.o: /usr/src/linux/include/asm/segment.h
packet_monitor.o: /usr/src/linux/include/asm/cpufeature.h
packet_monitor.o: /usr/src/linux/include/linux/threads.h
packet_monitor.o: /usr/src/linux/include/linux/vfs.h
packet_monitor.o: /usr/src/linux/include/asm/statfs.h
packet_monitor.o: /usr/src/linux/include/linux/net.h
packet_monitor.o: /usr/src/linux/include/linux/socket.h
packet_monitor.o: /usr/src/linux/include/asm/socket.h
packet_monitor.o: /usr/src/linux/include/asm/sockios.h
packet_monitor.o: /usr/src/linux/include/linux/sockios.h
packet_monitor.o: /usr/src/linux/include/linux/uio.h
packet_monitor.o: /usr/src/linux/include/linux/kdev_t.h
packet_monitor.o: /usr/src/linux/include/linux/ioctl.h
packet_monitor.o: /usr/src/linux/include/asm/ioctl.h
packet_monitor.o: /usr/src/linux/include/linux/dcache.h
packet_monitor.o: /usr/src/linux/include/linux/mount.h
packet_monitor.o: /usr/src/linux/include/linux/stat.h
packet_monitor.o: /usr/src/linux/include/asm/stat.h
packet_monitor.o: /usr/src/linux/include/linux/cache.h
packet_monitor.o: /usr/src/linux/include/asm/cache.h
packet_monitor.o: /usr/src/linux/include/linux/string.h
packet_monitor.o: /usr/src/linux/include/asm/string.h
packet_monitor.o: /usr/src/linux/include/asm/bitops.h
packet_monitor.o: /usr/src/linux/include/asm/semaphore.h
packet_monitor.o: /usr/src/linux/include/asm/system.h
packet_monitor.o: /usr/src/linux/include/linux/bitops.h
packet_monitor.o: /usr/src/linux/include/linux/rwsem.h
packet_monitor.o: /usr/src/linux/include/asm/rwsem.h
packet_monitor.o: /usr/src/linux/include/asm/byteorder.h
packet_monitor.o: /usr/src/linux/include/linux/byteorder/little_endian.h
packet_monitor.o: /usr/src/linux/include/linux/byteorder/swab.h
packet_monitor.o: /usr/src/linux/include/linux/byteorder/generic.h
packet_monitor.o: /usr/src/linux/include/linux/pipe_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/minix_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/ext2_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/hpfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/ntfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/msdos_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/umsdos_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/iso_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/nfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/nfs.h
packet_monitor.o: /usr/src/linux/include/linux/sunrpc/msg_prot.h
packet_monitor.o: /usr/src/linux/include/linux/sysv_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/affs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/a.out.h
packet_monitor.o: /usr/src/linux/include/asm/a.out.h
packet_monitor.o: /usr/src/linux/include/linux/ufs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/efs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/coda_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/coda.h
packet_monitor.o: /usr/src/linux/include/linux/romfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/shmem_fs.h
packet_monitor.o: /usr/src/linux/include/linux/smb_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/hfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/adfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/qnx4_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/qnxtypes.h
packet_monitor.o: /usr/src/linux/include/linux/reiserfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/bfs_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/udf_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/ncp_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/proc_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/usbdev_fs_i.h
packet_monitor.o: /usr/src/linux/include/linux/quota.h
packet_monitor.o: /usr/src/linux/include/linux/errno.h
packet_monitor.o: /usr/src/linux/include/asm/errno.h
packet_monitor.o: /usr/src/linux/include/linux/fcntl.h
packet_monitor.o: /usr/src/linux/include/asm/fcntl.h
packet_monitor.o: /usr/src/linux/include/linux/minix_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/ext2_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/hpfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/ntfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/msdos_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/fat_cvf.h
packet_monitor.o: /usr/src/linux/include/linux/iso_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/nfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/sysv_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/affs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/ufs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/ufs_fs.h
packet_monitor.o: /usr/src/linux/include/linux/efs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/romfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/smb_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/smb.h
packet_monitor.o: /usr/src/linux/include/linux/hfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/adfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/qnx4_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/qnx4_fs.h
packet_monitor.o: /usr/src/linux/include/linux/reiserfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/tqueue.h
packet_monitor.o: /usr/src/linux/include/linux/bfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/udf_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/version.h
packet_monitor.o: /usr/src/linux/include/linux/ncp_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/ncp_mount.h
packet_monitor.o: /usr/src/linux/include/linux/ncp.h
packet_monitor.o: /usr/src/linux/include/linux/usbdev_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/cramfs_fs_sb.h
packet_monitor.o: /usr/src/linux/include/linux/personality.h
packet_monitor.o: /usr/src/linux/include/asm/current.h
packet_monitor.o: /usr/src/linux/include/linux/times.h
packet_monitor.o: /usr/src/linux/include/linux/timex.h
packet_monitor.o: /usr/src/linux/include/asm/timex.h
packet_monitor.o: /usr/src/linux/include/asm/msr.h
packet_monitor.o: /usr/src/linux/include/asm/mmu.h
packet_monitor.o: /usr/src/linux/include/linux/smp.h
packet_monitor.o: /usr/src/linux/include/asm/smp.h
packet_monitor.o: /usr/src/linux/include/asm/fixmap.h
packet_monitor.o: /usr/src/linux/include/asm/apicdef.h
packet_monitor.o: /usr/src/linux/include/asm/mpspec.h
packet_monitor.o: /usr/src/linux/include/asm/io_apic.h
packet_monitor.o: /usr/src/linux/include/asm/apic.h
packet_monitor.o: /usr/src/linux/include/linux/tty.h
packet_monitor.o: /usr/src/linux/include/linux/major.h
packet_monitor.o: /usr/src/linux/include/linux/termios.h
packet_monitor.o: /usr/src/linux/include/asm/termios.h
packet_monitor.o: /usr/src/linux/include/asm/termbits.h
packet_monitor.o: /usr/src/linux/include/asm/ioctls.h
packet_monitor.o: /usr/src/linux/include/linux/tty_driver.h
packet_monitor.o: /usr/src/linux/include/linux/tty_ldisc.h
packet_monitor.o: /usr/src/linux/include/linux/sem.h
packet_monitor.o: /usr/src/linux/include/linux/ipc.h
packet_monitor.o: /usr/src/linux/include/asm/ipcbuf.h
packet_monitor.o: /usr/src/linux/include/asm/sembuf.h
packet_monitor.o: /usr/src/linux/include/linux/signal.h
packet_monitor.o: /usr/src/linux/include/asm/signal.h
packet_monitor.o: /usr/src/linux/include/asm/siginfo.h
packet_monitor.o: /usr/src/linux/include/linux/securebits.h
packet_monitor.o: /usr/src/linux/include/linux/fs_struct.h
packet_monitor.o: /usr/src/linux/include/linux/param.h
packet_monitor.o: /usr/src/linux/include/linux/resource.h
packet_monitor.o: /usr/src/linux/include/asm/resource.h
packet_monitor.o: /usr/src/linux/include/linux/timer.h
packet_monitor.o: /usr/src/linux/include/linux/mmzone.h
packet_monitor.o: /usr/src/linux/include/linux/swap.h
packet_monitor.o: /usr/src/linux/include/asm/pgtable.h
packet_monitor.o: /usr/src/linux/include/asm/pgtable-2level.h
packet_monitor.o: /usr/src/linux/include/linux/module.h
packet_monitor.o: /usr/src/linux/include/linux/netfilter.h
packet_monitor.o: /usr/src/linux/include/linux/init.h
packet_monitor.o: /usr/src/linux/include/linux/skbuff.h
packet_monitor.o: /usr/src/linux/include/linux/highmem.h
packet_monitor.o: /usr/src/linux/include/asm/pgalloc.h
packet_monitor.o: /usr/src/linux/include/linux/if.h
packet_monitor.o: /usr/src/linux/include/linux/netfilter_ipv4.h
packet_monitor.o: /usr/src/linux/include/linux/in.h
packet_monitor.o: /usr/src/linux/include/linux/ip.h
packet_monitor.o: /usr/src/linux/include/net/ip.h
packet_monitor.o: /usr/src/linux/include/linux/netdevice.h
packet_monitor.o: /usr/src/linux/include/linux/if_ether.h
packet_monitor.o: /usr/src/linux/include/linux/if_packet.h
packet_monitor.o: /usr/src/linux/include/linux/interrupt.h
packet_monitor.o: /usr/src/linux/include/asm/hardirq.h
packet_monitor.o: /usr/src/linux/include/linux/irq.h
packet_monitor.o: /usr/src/linux/include/asm/irq.h
packet_monitor.o: /usr/src/linux/include/asm/hw_irq.h
packet_monitor.o: /usr/src/linux/include/linux/irq_cpustat.h
packet_monitor.o: /usr/src/linux/include/asm/softirq.h
packet_monitor.o: /usr/src/linux/include/linux/notifier.h
packet_monitor.o: /usr/src/linux/include/linux/inetdevice.h
packet_monitor.o: /usr/src/linux/include/linux/in_route.h
packet_monitor.o: /usr/src/linux/include/net/route.h
packet_monitor.o: /usr/src/linux/include/net/dst.h
packet_monitor.o: /usr/src/linux/include/net/neighbour.h
packet_monitor.o: /usr/src/linux/include/net/inetpeer.h
packet_monitor.o: /usr/src/linux/include/linux/rtnetlink.h
packet_monitor.o: /usr/src/linux/include/linux/netlink.h
packet_monitor.o: /usr/src/linux/include/linux/route.h
packet_monitor.o: /usr/src/linux/include/net/arp.h
packet_monitor.o: /usr/src/linux/include/linux/if_arp.h
packet_monitor.o: /usr/src/linux/include/net/snmp.h
packet_monitor.o: /usr/src/linux/include/net/sock.h
packet_monitor.o: /usr/src/linux/include/linux/icmp.h
packet_monitor.o: /usr/src/linux/include/linux/tcp.h
packet_monitor.o: /usr/src/linux/include/net/protocol.h
packet_monitor.o: /usr/src/linux/include/linux/in6.h
packet_monitor.o: /usr/src/linux/include/linux/filter.h
packet_monitor.o: /usr/src/linux/include/linux/udp.h
packet_monitor.o: /usr/include/sys/syscall.h
packet_monitor.o: /usr/src/linux/include/asm/unistd.h
packet_monitor.o: /usr/include/bits/syscall.h
packet_monitor.o: /usr/src/linux/include/linux/unistd.h /usr/include/endian.h
packet_monitor.o: /usr/include/features.h /usr/include/sys/cdefs.h
packet_monitor.o: /usr/include/gnu/stubs.h /usr/include/bits/endian.h
packet_monitor.o: /usr/include/unistd.h /usr/include/bits/posix_opt.h
packet_monitor.o: /usr/include/bits/types.h
packet_monitor.o: /usr/lib/gcc-lib/i386-redhat-linux/2.96/include/stddef.h
packet_monitor.o: /usr/include/bits/confname.h
packet_monitor.o: /usr/src/linux/include/linux/devfs_fs_kernel.h
packet_monitor.o: /usr/src/linux/include/linux/locks.h
packet_monitor.o: /usr/src/linux/include/linux/pagemap.h include/sniff.h
