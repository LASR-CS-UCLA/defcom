public class main {
    public static void main(String argv[]) {
      //System.out.println(System.mapLibraryName("kernel_comm"));
	System.loadLibrary("kernel_comm");
	kernel_comm.init();	
	kernel_comm.get_kernel_info();
	kernel_comm.set_my_stamp(50 , 200 );
	kernel_comm.set_victim_and_rl(234, 240);
	kernel_comm.set_peer_stamp(230, 100,200);
	kernel_comm.close_devices();
    }
}
