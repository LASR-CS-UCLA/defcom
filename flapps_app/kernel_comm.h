/* Author: Ivan Chen          10/27/03
 *
 * this header file lists all the variables and functions for kernel_comm.c
 */

extern int stamp_fd;
extern int defcomc_fd;
extern int set_victim_and_rl(unsigned int victim_IP_addr, int bandwidth_limit);
extern int set_peer_stamp(unsigned int neighbor_peer_IP_addr, int approved_stamp,int monitored_stamp);
extern int set_my_stamp(int my_approved_stamp, int my_monitored_stamp);
extern void get_kernel_info(struct childs *childs_kernel_info);
extern int init();
extern void close_devices();
