.SUFFIXES: .c .o

# CUSTOMIZE THIS
LINUX_SRC = /usr/src/linux

GCC = gcc

# END CUSTOMIZE
INCLUDE = -I../../include -I$(LINUX_SRC)/include

CFLAGS = -g -c -O -Wall -Wunused $(INCLUDE) -D__KERNEL__ -DMODULE -fno-strict-aliasing
COMPILE.c=$(GCC) $(CFLAGS) $(INCLUDE)

#SRCS = acc.c accdev.c accread_dev.c
SRCS = acc.c accdev.c

#ALL:	acc.o accdev.o accread_dev.o
#	ld -m elf_i386 -r -o accmod.o acc.o accdev.o accread_dev.o
ALL:	acc.o accdev.o 
	ld -m elf_i386 -r -o accmod.o acc.o accdev.o

.c.o:
	$(COMPILE.c) $<

clean: FORCE
	$(RM) *.o core

FORCE:

depend:
	makedepend -- $(CFLAGS) -- $(SRCS) 
# DO NOT DELETE THIS LINE -- mkdep uses it.	


stampdev.o: ../include/stampdev.h /usr/include/bits/confname.h
stampdev.o: /usr/include/bits/endian.h /usr/include/bits/environments.h
stampdev.o: /usr/include/bits/posix_opt.h /usr/include/bits/pthreadtypes.h
stampdev.o: /usr/include/bits/sched.h /usr/include/bits/syscall.h
stampdev.o: /usr/include/bits/types.h /usr/include/bits/wordsize.h
stampdev.o: /usr/include/endian.h /usr/include/features.h
stampdev.o: /usr/include/getopt.h /usr/include/gnu/stubs.h
stampdev.o: /usr/include/sys/cdefs.h /usr/include/sys/syscall.h
stampdev.o: /usr/include/unistd.h
stampdev.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdarg.h
stampdev.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stddef.h
stampdev.o: /usr/src/linux/include/asm/a.out.h
stampdev.o: /usr/src/linux/include/asm/apicdef.h
stampdev.o: /usr/src/linux/include/asm/apic.h
stampdev.o: /usr/src/linux/include/asm/atomic.h
stampdev.o: /usr/src/linux/include/asm/bitops.h
stampdev.o: /usr/src/linux/include/asm/byteorder.h
stampdev.o: /usr/src/linux/include/asm/cache.h
stampdev.o: /usr/src/linux/include/asm/cpufeature.h
stampdev.o: /usr/src/linux/include/asm/current.h
stampdev.o: /usr/src/linux/include/asm/errno.h
stampdev.o: /usr/src/linux/include/asm/fcntl.h
stampdev.o: /usr/src/linux/include/asm/fixmap.h
stampdev.o: /usr/src/linux/include/asm/hardirq.h
stampdev.o: /usr/src/linux/include/asm/hw_irq.h
stampdev.o: /usr/src/linux/include/asm/io_apic.h
stampdev.o: /usr/src/linux/include/asm/ioctl.h
stampdev.o: /usr/src/linux/include/asm/ioctls.h
stampdev.o: /usr/src/linux/include/asm/ipcbuf.h
stampdev.o: /usr/src/linux/include/asm/irq.h
stampdev.o: /usr/src/linux/include/asm/math_emu.h
stampdev.o: /usr/src/linux/include/asm/mmu.h
stampdev.o: /usr/src/linux/include/asm/mpspec.h
stampdev.o: /usr/src/linux/include/asm/msr.h /usr/src/linux/include/asm/page.h
stampdev.o: /usr/src/linux/include/asm/param.h
stampdev.o: /usr/src/linux/include/asm/pgalloc.h
stampdev.o: /usr/src/linux/include/asm/pgtable-2level.h
stampdev.o: /usr/src/linux/include/asm/pgtable.h
stampdev.o: /usr/src/linux/include/asm/posix_types.h
stampdev.o: /usr/src/linux/include/asm/processor.h
stampdev.o: /usr/src/linux/include/asm/ptrace.h
stampdev.o: /usr/src/linux/include/asm/resource.h
stampdev.o: /usr/src/linux/include/asm/rwlock.h
stampdev.o: /usr/src/linux/include/asm/rwsem.h
stampdev.o: /usr/src/linux/include/asm/segment.h
stampdev.o: /usr/src/linux/include/asm/semaphore.h
stampdev.o: /usr/src/linux/include/asm/sembuf.h
stampdev.o: /usr/src/linux/include/asm/sigcontext.h
stampdev.o: /usr/src/linux/include/asm/siginfo.h
stampdev.o: /usr/src/linux/include/asm/signal.h
stampdev.o: /usr/src/linux/include/asm/smp.h
stampdev.o: /usr/src/linux/include/asm/socket.h
stampdev.o: /usr/src/linux/include/asm/sockios.h
stampdev.o: /usr/src/linux/include/asm/softirq.h
stampdev.o: /usr/src/linux/include/asm/spinlock.h
stampdev.o: /usr/src/linux/include/asm/statfs.h
stampdev.o: /usr/src/linux/include/asm/stat.h
stampdev.o: /usr/src/linux/include/asm/string.h
stampdev.o: /usr/src/linux/include/asm/system.h
stampdev.o: /usr/src/linux/include/asm/termbits.h
stampdev.o: /usr/src/linux/include/asm/termios.h
stampdev.o: /usr/src/linux/include/asm/timex.h
stampdev.o: /usr/src/linux/include/asm/types.h
stampdev.o: /usr/src/linux/include/asm/uaccess.h
stampdev.o: /usr/src/linux/include/asm/unistd.h
stampdev.o: /usr/src/linux/include/asm/vm86.h
stampdev.o: /usr/src/linux/include/linux/adfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/adfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/affs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/affs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/a.out.h
stampdev.o: /usr/src/linux/include/linux/autoconf.h
stampdev.o: /usr/src/linux/include/linux/bfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/bfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/binfmts.h
stampdev.o: /usr/src/linux/include/linux/bitops.h
stampdev.o: /usr/src/linux/include/linux/byteorder/generic.h
stampdev.o: /usr/src/linux/include/linux/byteorder/little_endian.h
stampdev.o: /usr/src/linux/include/linux/byteorder/swab.h
stampdev.o: /usr/src/linux/include/linux/cache.h
stampdev.o: /usr/src/linux/include/linux/capability.h
stampdev.o: /usr/src/linux/include/linux/coda_fs_i.h
stampdev.o: /usr/src/linux/include/linux/coda.h
stampdev.o: /usr/src/linux/include/linux/config.h
stampdev.o: /usr/src/linux/include/linux/cramfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/dcache.h
stampdev.o: /usr/src/linux/include/linux/devfs_fs_kernel.h
stampdev.o: /usr/src/linux/include/linux/efs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/efs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/errno.h
stampdev.o: /usr/src/linux/include/linux/ext2_fs_i.h
stampdev.o: /usr/src/linux/include/linux/ext2_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/fat_cvf.h
stampdev.o: /usr/src/linux/include/linux/fcntl.h
stampdev.o: /usr/src/linux/include/linux/filter.h
stampdev.o: /usr/src/linux/include/linux/fs.h
stampdev.o: /usr/src/linux/include/linux/fs_struct.h
stampdev.o: /usr/src/linux/include/linux/hfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/hfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/highmem.h
stampdev.o: /usr/src/linux/include/linux/hpfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/hpfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/icmp.h
stampdev.o: /usr/src/linux/include/linux/if_arp.h
stampdev.o: /usr/src/linux/include/linux/if_ether.h
stampdev.o: /usr/src/linux/include/linux/if.h
stampdev.o: /usr/src/linux/include/linux/if_packet.h
stampdev.o: /usr/src/linux/include/linux/in6.h
stampdev.o: /usr/src/linux/include/linux/inetdevice.h
stampdev.o: /usr/src/linux/include/linux/in.h
stampdev.o: /usr/src/linux/include/linux/init.h
stampdev.o: /usr/src/linux/include/linux/in_route.h
stampdev.o: /usr/src/linux/include/linux/interrupt.h
stampdev.o: /usr/src/linux/include/linux/ioctl.h
stampdev.o: /usr/src/linux/include/linux/ipc.h
stampdev.o: /usr/src/linux/include/linux/ip.h
stampdev.o: /usr/src/linux/include/linux/irq_cpustat.h
stampdev.o: /usr/src/linux/include/linux/irq.h
stampdev.o: /usr/src/linux/include/linux/iso_fs_i.h
stampdev.o: /usr/src/linux/include/linux/iso_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/kdev_t.h
stampdev.o: /usr/src/linux/include/linux/kernel.h
stampdev.o: /usr/src/linux/include/linux/limits.h
stampdev.o: /usr/src/linux/include/linux/linkage.h
stampdev.o: /usr/src/linux/include/linux/list.h
stampdev.o: /usr/src/linux/include/linux/locks.h
stampdev.o: /usr/src/linux/include/linux/major.h
stampdev.o: /usr/src/linux/include/linux/malloc.h
stampdev.o: /usr/src/linux/include/linux/minix_fs_i.h
stampdev.o: /usr/src/linux/include/linux/minix_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/mm.h
stampdev.o: /usr/src/linux/include/linux/mmzone.h
stampdev.o: /usr/src/linux/include/linux/module.h
stampdev.o: /usr/src/linux/include/linux/mount.h
stampdev.o: /usr/src/linux/include/linux/msdos_fs_i.h
stampdev.o: /usr/src/linux/include/linux/msdos_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/ncp_fs_i.h
stampdev.o: /usr/src/linux/include/linux/ncp_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/ncp.h
stampdev.o: /usr/src/linux/include/linux/ncp_mount.h
stampdev.o: /usr/src/linux/include/linux/netdevice.h
stampdev.o: /usr/src/linux/include/linux/netfilter.h
stampdev.o: /usr/src/linux/include/linux/netfilter_ipv4.h
stampdev.o: /usr/src/linux/include/linux/net.h
stampdev.o: /usr/src/linux/include/linux/netlink.h
stampdev.o: /usr/src/linux/include/linux/nfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/nfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/nfs.h
stampdev.o: /usr/src/linux/include/linux/notifier.h
stampdev.o: /usr/src/linux/include/linux/ntfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/ntfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/pagemap.h
stampdev.o: /usr/src/linux/include/linux/param.h
stampdev.o: /usr/src/linux/include/linux/personality.h
stampdev.o: /usr/src/linux/include/linux/pipe_fs_i.h
stampdev.o: /usr/src/linux/include/linux/posix_types.h
stampdev.o: /usr/src/linux/include/linux/proc_fs_i.h
stampdev.o: /usr/src/linux/include/linux/ptrace.h
stampdev.o: /usr/src/linux/include/linux/qnx4_fs.h
stampdev.o: /usr/src/linux/include/linux/qnx4_fs_i.h
stampdev.o: /usr/src/linux/include/linux/qnx4_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/qnxtypes.h
stampdev.o: /usr/src/linux/include/linux/quota.h
stampdev.o: /usr/src/linux/include/linux/reiserfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/reiserfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/resource.h
stampdev.o: /usr/src/linux/include/linux/romfs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/romfs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/route.h
stampdev.o: /usr/src/linux/include/linux/rtnetlink.h
stampdev.o: /usr/src/linux/include/linux/rwsem.h
stampdev.o: /usr/src/linux/include/linux/sched.h
stampdev.o: /usr/src/linux/include/linux/securebits.h
stampdev.o: /usr/src/linux/include/linux/sem.h
stampdev.o: /usr/src/linux/include/linux/shmem_fs.h
stampdev.o: /usr/src/linux/include/linux/signal.h
stampdev.o: /usr/src/linux/include/linux/skbuff.h
stampdev.o: /usr/src/linux/include/linux/slab.h
stampdev.o: /usr/src/linux/include/linux/smb_fs_i.h
stampdev.o: /usr/src/linux/include/linux/smb_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/smb.h
stampdev.o: /usr/src/linux/include/linux/smp.h
stampdev.o: /usr/src/linux/include/linux/socket.h
stampdev.o: /usr/src/linux/include/linux/sockios.h
stampdev.o: /usr/src/linux/include/linux/spinlock.h
stampdev.o: /usr/src/linux/include/linux/stat.h
stampdev.o: /usr/src/linux/include/linux/stddef.h
stampdev.o: /usr/src/linux/include/linux/string.h
stampdev.o: /usr/src/linux/include/linux/sunrpc/msg_prot.h
stampdev.o: /usr/src/linux/include/linux/swap.h
stampdev.o: /usr/src/linux/include/linux/sysv_fs_i.h
stampdev.o: /usr/src/linux/include/linux/sysv_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/tcp.h
stampdev.o: /usr/src/linux/include/linux/termios.h
stampdev.o: /usr/src/linux/include/linux/threads.h
stampdev.o: /usr/src/linux/include/linux/time.h
stampdev.o: /usr/src/linux/include/linux/timer.h
stampdev.o: /usr/src/linux/include/linux/times.h
stampdev.o: /usr/src/linux/include/linux/timex.h
stampdev.o: /usr/src/linux/include/linux/tqueue.h
stampdev.o: /usr/src/linux/include/linux/tty_driver.h
stampdev.o: /usr/src/linux/include/linux/tty.h
stampdev.o: /usr/src/linux/include/linux/tty_ldisc.h
stampdev.o: /usr/src/linux/include/linux/types.h
stampdev.o: /usr/src/linux/include/linux/udf_fs_i.h
stampdev.o: /usr/src/linux/include/linux/udf_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/udp.h
stampdev.o: /usr/src/linux/include/linux/ufs_fs.h
stampdev.o: /usr/src/linux/include/linux/ufs_fs_i.h
stampdev.o: /usr/src/linux/include/linux/ufs_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/uio.h
stampdev.o: /usr/src/linux/include/linux/umsdos_fs_i.h
stampdev.o: /usr/src/linux/include/linux/unistd.h
stampdev.o: /usr/src/linux/include/linux/usbdev_fs_i.h
stampdev.o: /usr/src/linux/include/linux/usbdev_fs_sb.h
stampdev.o: /usr/src/linux/include/linux/version.h
stampdev.o: /usr/src/linux/include/linux/vfs.h
stampdev.o: /usr/src/linux/include/linux/vmalloc.h
stampdev.o: /usr/src/linux/include/linux/wait.h
stampdev.o: /usr/src/linux/include/net/arp.h /usr/src/linux/include/net/dst.h
stampdev.o: /usr/src/linux/include/net/inetpeer.h
stampdev.o: /usr/src/linux/include/net/ip.h
stampdev.o: /usr/src/linux/include/net/neighbour.h
stampdev.o: /usr/src/linux/include/net/protocol.h
stampdev.o: /usr/src/linux/include/net/route.h
stampdev.o: /usr/src/linux/include/net/snmp.h
stampdev.o: /usr/src/linux/include/net/sock.h
stamping.o: ../include/constants.h ../include/stampdev.h
stamping.o: /usr/include/bits/confname.h /usr/include/bits/endian.h
stamping.o: /usr/include/bits/environments.h /usr/include/bits/posix_opt.h
stamping.o: /usr/include/bits/pthreadtypes.h /usr/include/bits/sched.h
stamping.o: /usr/include/bits/syscall.h /usr/include/bits/types.h
stamping.o: /usr/include/bits/wordsize.h /usr/include/endian.h
stamping.o: /usr/include/features.h /usr/include/getopt.h
stamping.o: /usr/include/gnu/stubs.h /usr/include/sys/cdefs.h
stamping.o: /usr/include/sys/syscall.h /usr/include/unistd.h
stamping.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stdarg.h
stamping.o: /usr/local/lib/gcc-lib/i686-pc-linux-gnu/3.0.1/include/stddef.h
stamping.o: /usr/src/linux/include/asm/a.out.h
stamping.o: /usr/src/linux/include/asm/apicdef.h
stamping.o: /usr/src/linux/include/asm/apic.h
stamping.o: /usr/src/linux/include/asm/atomic.h
stamping.o: /usr/src/linux/include/asm/bitops.h
stamping.o: /usr/src/linux/include/asm/byteorder.h
stamping.o: /usr/src/linux/include/asm/cache.h
stamping.o: /usr/src/linux/include/asm/checksum.h
stamping.o: /usr/src/linux/include/asm/cpufeature.h
stamping.o: /usr/src/linux/include/asm/current.h
stamping.o: /usr/src/linux/include/asm/errno.h
stamping.o: /usr/src/linux/include/asm/fcntl.h
stamping.o: /usr/src/linux/include/asm/fixmap.h
stamping.o: /usr/src/linux/include/asm/hardirq.h
stamping.o: /usr/src/linux/include/asm/hw_irq.h
stamping.o: /usr/src/linux/include/asm/io_apic.h
stamping.o: /usr/src/linux/include/asm/ioctl.h
stamping.o: /usr/src/linux/include/asm/ioctls.h
stamping.o: /usr/src/linux/include/asm/ipcbuf.h
stamping.o: /usr/src/linux/include/asm/irq.h
stamping.o: /usr/src/linux/include/asm/math_emu.h
stamping.o: /usr/src/linux/include/asm/mmu.h
stamping.o: /usr/src/linux/include/asm/mpspec.h
stamping.o: /usr/src/linux/include/asm/msr.h /usr/src/linux/include/asm/page.h
stamping.o: /usr/src/linux/include/asm/param.h
stamping.o: /usr/src/linux/include/asm/pgalloc.h
stamping.o: /usr/src/linux/include/asm/pgtable-2level.h
stamping.o: /usr/src/linux/include/asm/pgtable.h
stamping.o: /usr/src/linux/include/asm/posix_types.h
stamping.o: /usr/src/linux/include/asm/processor.h
stamping.o: /usr/src/linux/include/asm/ptrace.h
stamping.o: /usr/src/linux/include/asm/resource.h
stamping.o: /usr/src/linux/include/asm/rwlock.h
stamping.o: /usr/src/linux/include/asm/rwsem.h
stamping.o: /usr/src/linux/include/asm/segment.h
stamping.o: /usr/src/linux/include/asm/semaphore.h
stamping.o: /usr/src/linux/include/asm/sembuf.h
stamping.o: /usr/src/linux/include/asm/sigcontext.h
stamping.o: /usr/src/linux/include/asm/siginfo.h
stamping.o: /usr/src/linux/include/asm/signal.h
stamping.o: /usr/src/linux/include/asm/smp.h
stamping.o: /usr/src/linux/include/asm/socket.h
stamping.o: /usr/src/linux/include/asm/sockios.h
stamping.o: /usr/src/linux/include/asm/softirq.h
stamping.o: /usr/src/linux/include/asm/spinlock.h
stamping.o: /usr/src/linux/include/asm/statfs.h
stamping.o: /usr/src/linux/include/asm/stat.h
stamping.o: /usr/src/linux/include/asm/string.h
stamping.o: /usr/src/linux/include/asm/system.h
stamping.o: /usr/src/linux/include/asm/termbits.h
stamping.o: /usr/src/linux/include/asm/termios.h
stamping.o: /usr/src/linux/include/asm/timex.h
stamping.o: /usr/src/linux/include/asm/types.h
stamping.o: /usr/src/linux/include/asm/uaccess.h
stamping.o: /usr/src/linux/include/asm/unistd.h
stamping.o: /usr/src/linux/include/asm/vm86.h
stamping.o: /usr/src/linux/include/linux/adfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/adfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/affs_fs_i.h
stamping.o: /usr/src/linux/include/linux/affs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/a.out.h
stamping.o: /usr/src/linux/include/linux/autoconf.h
stamping.o: /usr/src/linux/include/linux/bfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/bfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/binfmts.h
stamping.o: /usr/src/linux/include/linux/bitops.h
stamping.o: /usr/src/linux/include/linux/byteorder/generic.h
stamping.o: /usr/src/linux/include/linux/byteorder/little_endian.h
stamping.o: /usr/src/linux/include/linux/byteorder/swab.h
stamping.o: /usr/src/linux/include/linux/cache.h
stamping.o: /usr/src/linux/include/linux/capability.h
stamping.o: /usr/src/linux/include/linux/coda_fs_i.h
stamping.o: /usr/src/linux/include/linux/coda.h
stamping.o: /usr/src/linux/include/linux/config.h
stamping.o: /usr/src/linux/include/linux/cramfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/dcache.h
stamping.o: /usr/src/linux/include/linux/devfs_fs_kernel.h
stamping.o: /usr/src/linux/include/linux/efs_fs_i.h
stamping.o: /usr/src/linux/include/linux/efs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/errno.h
stamping.o: /usr/src/linux/include/linux/ext2_fs_i.h
stamping.o: /usr/src/linux/include/linux/ext2_fs_sb.h
stamping.o: /usr/src/linux/include/linux/fat_cvf.h
stamping.o: /usr/src/linux/include/linux/fcntl.h
stamping.o: /usr/src/linux/include/linux/filter.h
stamping.o: /usr/src/linux/include/linux/fs.h
stamping.o: /usr/src/linux/include/linux/fs_struct.h
stamping.o: /usr/src/linux/include/linux/hfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/hfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/highmem.h
stamping.o: /usr/src/linux/include/linux/hpfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/hpfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/icmp.h
stamping.o: /usr/src/linux/include/linux/if_arp.h
stamping.o: /usr/src/linux/include/linux/if_ether.h
stamping.o: /usr/src/linux/include/linux/if.h
stamping.o: /usr/src/linux/include/linux/if_packet.h
stamping.o: /usr/src/linux/include/linux/in6.h
stamping.o: /usr/src/linux/include/linux/inetdevice.h
stamping.o: /usr/src/linux/include/linux/in.h
stamping.o: /usr/src/linux/include/linux/init.h
stamping.o: /usr/src/linux/include/linux/in_route.h
stamping.o: /usr/src/linux/include/linux/interrupt.h
stamping.o: /usr/src/linux/include/linux/ioctl.h
stamping.o: /usr/src/linux/include/linux/ipc.h
stamping.o: /usr/src/linux/include/linux/ip.h
stamping.o: /usr/src/linux/include/linux/irq_cpustat.h
stamping.o: /usr/src/linux/include/linux/irq.h
stamping.o: /usr/src/linux/include/linux/iso_fs_i.h
stamping.o: /usr/src/linux/include/linux/iso_fs_sb.h
stamping.o: /usr/src/linux/include/linux/kdev_t.h
stamping.o: /usr/src/linux/include/linux/kernel.h
stamping.o: /usr/src/linux/include/linux/limits.h
stamping.o: /usr/src/linux/include/linux/linkage.h
stamping.o: /usr/src/linux/include/linux/list.h
stamping.o: /usr/src/linux/include/linux/locks.h
stamping.o: /usr/src/linux/include/linux/major.h
stamping.o: /usr/src/linux/include/linux/malloc.h
stamping.o: /usr/src/linux/include/linux/minix_fs_i.h
stamping.o: /usr/src/linux/include/linux/minix_fs_sb.h
stamping.o: /usr/src/linux/include/linux/mm.h
stamping.o: /usr/src/linux/include/linux/mmzone.h
stamping.o: /usr/src/linux/include/linux/module.h
stamping.o: /usr/src/linux/include/linux/mount.h
stamping.o: /usr/src/linux/include/linux/msdos_fs_i.h
stamping.o: /usr/src/linux/include/linux/msdos_fs_sb.h
stamping.o: /usr/src/linux/include/linux/ncp_fs_i.h
stamping.o: /usr/src/linux/include/linux/ncp_fs_sb.h
stamping.o: /usr/src/linux/include/linux/ncp.h
stamping.o: /usr/src/linux/include/linux/ncp_mount.h
stamping.o: /usr/src/linux/include/linux/netdevice.h
stamping.o: /usr/src/linux/include/linux/netfilter.h
stamping.o: /usr/src/linux/include/linux/netfilter_ipv4.h
stamping.o: /usr/src/linux/include/linux/net.h
stamping.o: /usr/src/linux/include/linux/netlink.h
stamping.o: /usr/src/linux/include/linux/nfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/nfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/nfs.h
stamping.o: /usr/src/linux/include/linux/notifier.h
stamping.o: /usr/src/linux/include/linux/ntfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/ntfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/pagemap.h
stamping.o: /usr/src/linux/include/linux/param.h
stamping.o: /usr/src/linux/include/linux/personality.h
stamping.o: /usr/src/linux/include/linux/pipe_fs_i.h
stamping.o: /usr/src/linux/include/linux/posix_types.h
stamping.o: /usr/src/linux/include/linux/proc_fs_i.h
stamping.o: /usr/src/linux/include/linux/ptrace.h
stamping.o: /usr/src/linux/include/linux/qnx4_fs.h
stamping.o: /usr/src/linux/include/linux/qnx4_fs_i.h
stamping.o: /usr/src/linux/include/linux/qnx4_fs_sb.h
stamping.o: /usr/src/linux/include/linux/qnxtypes.h
stamping.o: /usr/src/linux/include/linux/quota.h
stamping.o: /usr/src/linux/include/linux/reiserfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/reiserfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/resource.h
stamping.o: /usr/src/linux/include/linux/romfs_fs_i.h
stamping.o: /usr/src/linux/include/linux/romfs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/route.h
stamping.o: /usr/src/linux/include/linux/rtnetlink.h
stamping.o: /usr/src/linux/include/linux/rwsem.h
stamping.o: /usr/src/linux/include/linux/sched.h
stamping.o: /usr/src/linux/include/linux/securebits.h
stamping.o: /usr/src/linux/include/linux/sem.h
stamping.o: /usr/src/linux/include/linux/shmem_fs.h
stamping.o: /usr/src/linux/include/linux/signal.h
stamping.o: /usr/src/linux/include/linux/skbuff.h
stamping.o: /usr/src/linux/include/linux/slab.h
stamping.o: /usr/src/linux/include/linux/smb_fs_i.h
stamping.o: /usr/src/linux/include/linux/smb_fs_sb.h
stamping.o: /usr/src/linux/include/linux/smb.h
stamping.o: /usr/src/linux/include/linux/smp.h
stamping.o: /usr/src/linux/include/linux/socket.h
stamping.o: /usr/src/linux/include/linux/sockios.h
stamping.o: /usr/src/linux/include/linux/spinlock.h
stamping.o: /usr/src/linux/include/linux/stat.h
stamping.o: /usr/src/linux/include/linux/stddef.h
stamping.o: /usr/src/linux/include/linux/string.h
stamping.o: /usr/src/linux/include/linux/sunrpc/msg_prot.h
stamping.o: /usr/src/linux/include/linux/swap.h
stamping.o: /usr/src/linux/include/linux/sysv_fs_i.h
stamping.o: /usr/src/linux/include/linux/sysv_fs_sb.h
stamping.o: /usr/src/linux/include/linux/tcp.h
stamping.o: /usr/src/linux/include/linux/termios.h
stamping.o: /usr/src/linux/include/linux/threads.h
stamping.o: /usr/src/linux/include/linux/time.h
stamping.o: /usr/src/linux/include/linux/timer.h
stamping.o: /usr/src/linux/include/linux/times.h
stamping.o: /usr/src/linux/include/linux/timex.h
stamping.o: /usr/src/linux/include/linux/tqueue.h
stamping.o: /usr/src/linux/include/linux/tty_driver.h
stamping.o: /usr/src/linux/include/linux/tty.h
stamping.o: /usr/src/linux/include/linux/tty_ldisc.h
stamping.o: /usr/src/linux/include/linux/types.h
stamping.o: /usr/src/linux/include/linux/udf_fs_i.h
stamping.o: /usr/src/linux/include/linux/udf_fs_sb.h
stamping.o: /usr/src/linux/include/linux/udp.h
stamping.o: /usr/src/linux/include/linux/ufs_fs.h
stamping.o: /usr/src/linux/include/linux/ufs_fs_i.h
stamping.o: /usr/src/linux/include/linux/ufs_fs_sb.h
stamping.o: /usr/src/linux/include/linux/uio.h
stamping.o: /usr/src/linux/include/linux/umsdos_fs_i.h
stamping.o: /usr/src/linux/include/linux/unistd.h
stamping.o: /usr/src/linux/include/linux/usbdev_fs_i.h
stamping.o: /usr/src/linux/include/linux/usbdev_fs_sb.h
stamping.o: /usr/src/linux/include/linux/version.h
stamping.o: /usr/src/linux/include/linux/vfs.h
stamping.o: /usr/src/linux/include/linux/vmalloc.h
stamping.o: /usr/src/linux/include/linux/wait.h
stamping.o: /usr/src/linux/include/net/arp.h
stamping.o: /usr/src/linux/include/net/checksum.h
stamping.o: /usr/src/linux/include/net/dst.h
stamping.o: /usr/src/linux/include/net/inetpeer.h
stamping.o: /usr/src/linux/include/net/ip.h
stamping.o: /usr/src/linux/include/net/neighbour.h
stamping.o: /usr/src/linux/include/net/protocol.h
stamping.o: /usr/src/linux/include/net/route.h
stamping.o: /usr/src/linux/include/net/snmp.h
stamping.o: /usr/src/linux/include/net/sock.h
