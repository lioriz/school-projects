#define _DEFAULT_SOURCE
#include<netinet/in.h>
#include<errno.h>
#include<netdb.h>
#include<stdio.h> 
#include<stdlib.h>    
#include<string.h>    
#include<netinet/ip_icmp.h>   
#include<netinet/udp.h>   
#include<netinet/tcp.h>   
#include<netinet/ip.h>    
#include<netinet/if_ether.h>  
#include<net/ethernet.h>  
#include<sys/socket.h>
#include<arpa/inet.h>
#include<sys/ioctl.h>
#include<sys/time.h>
#include<sys/types.h>
#include<unistd.h>

#define MAX_SIZE 65536

int run;

void PrintEthernet(char* buff, FILE* log_txt)
{
	struct ethhdr *eth = (struct ethhdr *)(buff);
	
    printf("\n\n***********************New packet*************************\n");  
	printf("\nEthernet Header\n");
	printf("\t|-Source Address : %.2X-%.2X-%.2X-%.2X-%.2X-%.2X\n",eth->h_source[0],eth->h_source[1],eth->h_source[2],eth->h_source[3],eth->h_source[4],eth->h_source[5]);
	printf("\t|-Destination Address : %.2X-%.2X-%.2X-%.2X-%.2X-%.2X\n",eth->h_dest[0],eth->h_dest[1],eth->h_dest[2],eth->h_dest[3],eth->h_dest[4],eth->h_dest[5]);
	printf("\t|-Protocol : %d\n",eth->h_proto);
	
	fprintf(log_txt , "\n\n***********************New packet*************************\n");  
	fprintf(log_txt, "\nEthernet Header\n");
	fprintf(log_txt, "\t|-Source Address : %.2X-%.2X-%.2X-%.2X-%.2X-%.2X\n",eth->h_source[0],eth->h_source[1],eth->h_source[2],eth->h_source[3],eth->h_source[4],eth->h_source[5]);
	fprintf(log_txt, "\t|-Destination Address : %.2X-%.2X-%.2X-%.2X-%.2X-%.2X\n",eth->h_dest[0],eth->h_dest[1],eth->h_dest[2],eth->h_dest[3],eth->h_dest[4],eth->h_dest[5]);
	fprintf(log_txt, "\t|-Protocol : %d\n",eth->h_proto);
}

int PrintIp(char* buff, FILE* log_txt)
{
	struct iphdr *ip = (struct iphdr*)(buff + sizeof(struct ethhdr));
	struct sockaddr_in source = {0};
	struct sockaddr_in dest = {0};

	source.sin_addr.s_addr = ip->saddr;
	dest.sin_addr.s_addr = ip->daddr;
	printf("\nIp Header\n");
	printf("\t|-Version : %d\n",(unsigned int)ip->version);
	printf("\t|-Internet Header Length : %d DWORDS or %d Bytes\n",(unsigned int)ip->ihl,((unsigned int)(ip->ihl))*4);
	printf("\t|-Type Of Service : %d\n",(unsigned int)ip->tos);
	printf("\t|-Total Length : %d Bytes\n",ntohs(ip->tot_len));
	printf("\t|-Identification : %d\n",ntohs(ip->id));
	printf("\t|-Time To Live : %d\n",(unsigned int)ip->ttl);
	printf("\t|-Protocol : %d\n",(unsigned int)ip->protocol);
	printf("\t|-Header Checksum : %d\n",ntohs(ip->check));
	printf("\t|-Source IP : %s\n", inet_ntoa(source.sin_addr));
	printf("\t|-Destination IP : %s\n",inet_ntoa(dest.sin_addr));
	
	fprintf(log_txt, "\nIp Header\n");
	fprintf(log_txt, "\t|-Ip Version : %d\n",(unsigned int)ip->version);
	fprintf(log_txt, "\t|-Ip Header Length : %d DWORDS or %d Bytes\n",(unsigned int)ip->ihl,((unsigned int)(ip->ihl))*4);
	fprintf(log_txt, "\t|-Type Of Service : %d\n",(unsigned int)ip->tos);
	fprintf(log_txt, "\t|-Total Length : %d Bytes\n",ntohs(ip->tot_len));
	fprintf(log_txt, "\t|-Identification : %d\n",ntohs(ip->id));
	fprintf(log_txt, "\t|-Time To Live : %d\n",(unsigned int)ip->ttl);
	fprintf(log_txt, "\t|-Protocol : %d\n",(unsigned int)ip->protocol);
	fprintf(log_txt, "\t|-Header Checksum : %d\n",ntohs(ip->check));
	fprintf(log_txt, "\t|-Source IP : %s\n", inet_ntoa(source.sin_addr));
	fprintf(log_txt, "\t|-Destination IP : %s\n",inet_ntoa(dest.sin_addr));

	return (int)ip->protocol;
}

void PrintData(char* data , int Size, FILE* log_txt)
{
    int i , j;
    for(i=0 ; i < Size ; i++)
    {
        if( i!=0 && i%16==0)  
        {
            fprintf(log_txt , "         ");
            for(j=i-16 ; j<i ; j++)
            {
                if(data[j]>=32 && data[j]<=128)
                    fprintf(log_txt , "%c",(unsigned char)data[j]); 
                 
                else fprintf(log_txt , "."); 
            }
            fprintf(log_txt , "\n");
        } 
         
        if(i%16==0) fprintf(log_txt , "   ");
            fprintf(log_txt , " %02X",(unsigned int)data[i]);
                 
        if( i==Size-1) 
        {
            for(j=0;j<15-i%16;j++) 
            {
              fprintf(log_txt , "   "); 
            }
             
            fprintf(log_txt , "         ");
             
            for(j=i-i%16 ; j<=i ; j++)
            {
                if(data[j]>=32 && data[j]<=128) 
                {
                  fprintf(log_txt , "%c",(unsigned char)data[j]);
                }
                else
                {
                  fprintf(log_txt , ".");
                }
            }
             
            fprintf(log_txt ,  "\n" );
        }
    }
}

void PrintTcp(char* buff, FILE* log_txt)
{
    struct iphdr *iph = (struct iphdr *)( buff  + sizeof(struct ethhdr) );
	unsigned short iphdrlen = iph->ihl*4;
    struct tcphdr *tcph=(struct tcphdr*)(buff + iphdrlen + sizeof(struct ethhdr));
    int header_size =  sizeof(struct ethhdr) + iphdrlen + tcph->doff*4;
             
    fprintf(log_txt , "\n");
    fprintf(log_txt , "TCP Header\n");
    fprintf(log_txt , "   |-Source Port      : %u\n",ntohs(tcph->source));
    fprintf(log_txt , "   |-Destination Port : %u\n",ntohs(tcph->dest));
    fprintf(log_txt , "   |-Sequence Number    : %u\n",ntohl(tcph->seq));
    fprintf(log_txt , "   |-Acknowledge Number : %u\n",ntohl(tcph->ack_seq));
    fprintf(log_txt , "   |-Header Length      : %d DWORDS or %d BYTES\n" ,(unsigned int)tcph->doff,(unsigned int)tcph->doff*4);
    fprintf(log_txt , "   |-Urgent Flag          : %d\n",(unsigned int)tcph->urg);
    fprintf(log_txt , "   |-Acknowledgement Flag : %d\n",(unsigned int)tcph->ack);
    fprintf(log_txt , "   |-Push Flag            : %d\n",(unsigned int)tcph->psh);
    fprintf(log_txt , "   |-Reset Flag           : %d\n",(unsigned int)tcph->rst);
    fprintf(log_txt , "   |-Synchronise Flag     : %d\n",(unsigned int)tcph->syn);
    fprintf(log_txt , "   |-Finish Flag          : %d\n",(unsigned int)tcph->fin);
    fprintf(log_txt , "   |-Window         : %d\n",ntohs(tcph->window));
    fprintf(log_txt , "   |-Checksum       : %d\n",ntohs(tcph->check));
    fprintf(log_txt , "   |-Urgent Pointer : %d\n",tcph->urg_ptr);
    fprintf(log_txt , "\n");
    fprintf(log_txt , "                        DATA Dump                         ");
    fprintf(log_txt , "\n");
         
    fprintf(log_txt , "IP Header\n");
    PrintData(buff,iphdrlen, log_txt);
         
    fprintf(log_txt , "TCP Header\n");
    PrintData(buff+iphdrlen,tcph->doff*4, log_txt);
         
    fprintf(log_txt , "Data Payload\n");    
    fprintf(log_txt , "%s\n", buff + header_size);
                         
    fprintf(log_txt , "\n###########################################################");
}

void PrintUdp(char* buff, FILE* log_txt)
{
    struct iphdr *iph = (struct iphdr *)(buff +  sizeof(struct ethhdr));
	unsigned short iphdrlen = iph->ihl*4;
    struct udphdr *udph = (struct udphdr*)(buff + iphdrlen  + sizeof(struct ethhdr));
    int header_size =  sizeof(struct ethhdr) + iphdrlen + sizeof udph;
     
    fprintf(log_txt , "\n\n***********************UDP Packet*************************\n");
     
    fprintf(log_txt , "\nUDP Header\n");
    fprintf(log_txt , "   |-Source Port      : %d\n" , ntohs(udph->source));
    fprintf(log_txt , "   |-Destination Port : %d\n" , ntohs(udph->dest));
    fprintf(log_txt , "   |-UDP Length       : %d\n" , ntohs(udph->len));
    fprintf(log_txt , "   |-UDP Checksum     : %d\n" , ntohs(udph->check));
     
    fprintf(log_txt , "\n");
    fprintf(log_txt , "IP Header\n");
    PrintData(buff , iphdrlen, log_txt);
         
    fprintf(log_txt , "UDP Header\n");
    PrintData(buff+iphdrlen , sizeof udph, log_txt);
         
    fprintf(log_txt , "Data Payload\n");    
     
    PrintData(buff + header_size , sizeof(buff) - header_size, log_txt);
     
    fprintf(log_txt , "%s\n", buff + header_size);
}

void Run()
{
	FILE* log_txt;
	char buff[MAX_SIZE] = {0};
	struct sockaddr saddr;
	int saddrLen = sizeof(saddr), buflen = 0, protocol = 0, sock_raw = 0;

	sock_raw = socket(AF_PACKET , SOCK_RAW , htons(ETH_P_ALL)) ;
     
    if(sock_raw < 0)
    {
        perror("Socket Error");
        return;
    }	
	
	log_txt = fopen("SarkLog.txt", "a");
	
	if(log_txt == NULL)
	{
		return;
	}

	run = 1;
	
	while(run)
	{
		 
		buflen=recvfrom(sock_raw, buff, MAX_SIZE, 0, &saddr, (socklen_t *)&saddrLen);
		
		if(buflen < 0)
		{
			perror("recvfrom");
			return;
		}
		
		PrintEthernet(buff, log_txt);
		protocol = PrintIp(buff, log_txt);
		
		switch(protocol)
		{	
			case 6:
		    	PrintTcp(buff, log_txt);
		    	break;
         
        	case 17:
		        PrintUdp(buff, log_txt);
		        break;
         
        	default:
		    	fprintf(log_txt, "\n\n\t|-protocol is not UDP nor TCP\n\n");
		        break;
		}
	}
}


int main()
{
	Run();
	
	return 0;
}
