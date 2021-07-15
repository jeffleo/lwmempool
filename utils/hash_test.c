#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>

/* as of 5.3.3 */
const char * fulllist[] = {
"ATUNDEFINED",
"AT\%TSTEXT",
"AT+CGCMOD",
"ATFW+CGATT",
"ATFW+CGACT",
"ATFW+COPS",
"AT\%CMG",
"AT+CMSS",
"AT\%UPGCMD",
"AT\%FILECMD",
"AT\%FILEDATA",
"RING",
"NO CARRIER",
"+CMT",
"+CMTI",
"+CDS",
"+CDSI",
"%SOCKETEV",
"+CDUU",
"\%BOOTEV",
"+KCELL",
"+KSUP",
"+KTCP_IND",
"+KTCP_ACK",
"+KTCP_NOTIF",
"+KTCP_DATA",
"+KTCP_SRVREQ",
"+KCNX_IND",
"+WDSI",
"+WDSD",
"+KUDP_IND",
"+KUDP_DATA",
"+KUDP_NOTIF",
"+KUDP_RCV",
"+KUDP_DATA_MISSED",
"+CEREG",
"+CREG",
"+CRTDCP",
"+CEDRXP",
"+GNSSEV",
"+KHTTP_IND",
"+KHTTP_ERROR",
"+KFTP_IND",
"+KFTP_ERROR",
"+NVBU_IND",
"+SIM",
"+KTEMPMEAS",
"+ANTITHEFTEV",
"+DMEVENT",
"+DMAPPCMDIND",
"+DMFOTAIND",
"+DMFWUPGEV",
"+CEER",
"+KCELLMEAS",
"+DRCAT",
"ATS2",
"AT\%SETACFG",
"AT\%GETACFG",
"AT\%DEVINFO",
"AT\%EXE",
"AT\%SETBDELAY",
"AT\%DEVCFG",
"AT\%DEVCMD",
"AT\%CERTCMD",
"AT\%CERTCFG",
"AT\%COLLECTLOGS",
"AT\%APPLOG",
"AT\%SETSYSCFG",
"AT\%GETSYSCFG",
"AT\%BANDCAP",
"\%BATTERYMONINTERNAL",
"AT\%NVRESCFG",
"AT\%OTPCMD",
"AT\%SOCKETCMD",
"AT\%SOCKETDATA",
"AT\%SOCKETEV",
"AT\%PINGCMD",
"AT\%DNSRSLV",
"AT\%MQTTCFG",
"AT\%MQTTCMD",
"AT\%MQTTEV ",
"AT\%AWSIOTCFG",
"AT\%AWSIOTCMD",
"AT\%AWSIOTEV",
"AT\%TESTCFG",
"AT\%NWOPER ",
"AT\%RATACT ",
"AT\%RATEV ",
"AT\%RATIMGSEL ",
"\%RMEVU",
"\%LBSCMDU",
"\%NOTIFYEV",
"\%CPSMSU",
"AT\%IGNSSACT",
"AT\%IGNSSCFG",
"AT\%IGNSSINFO",
"AT\%IGNSSTST",
"AT\%IGNSSEV",
"AT\%IGNSSMEM",
"AT\%IGNSSCEP",
"AT\%IGNSSVER",
"\%CGEVU",
"\%CEER",
"\%IMSSTATEV",
"\%DREVNPEVU",
"\%LTERRU",
"+CEN1",
"+CEN2",
"+CIREPI",
"+CNEMS1",
"\%IMSEV",
"\%CEREGU",
"+CCIOTOPTI",
"AT+CFUN",
"AT+VZWAPNE",
"AT\%ECMAPI",
"AT\%PDNACT",
"AT\%APNN",
"AT\%CMATT",
"AT\%PDNSTAT",
"AT\%SIMCMD",
"AT\%RATSW",
"ATZ",
"AT&F0",
"AT+CGATT",
"AT+CGACT",
"AT+CGDCONT",
"AT+CGDSCONT",
"AT+COPS",
"AT\%SETURLIP",
"AT\%PDNSET",
"AT\%PDNRDP",
"AT\%LWM2MPDNRDP",
"AT\%SETROUTE",
"AT\%IMSINITEN",
"AT+CEUS",
"AT+CPSMS",
"AT+CEDRXS",
"AT\%CEDRXS",
"AT\%DATACMD",
"AT\%IMSCMD",
"AT+CGPADDR",
"AT\%MDMDBG",
"AT\%VER ",
"AT\%STATCM ",
"AT\%SIMSTAT ",
"AT+CEMODE ",
"AT\%CGINFO",
"\%CMEEU",
"AT+WDSTPF",
"\%IGNSSEVU",
"AT+WDSC",
"AT+WDSE",
"AT+AVDATASEND",
"AT+WDSG",
"AT+GNSSSTART",
"AT+WDSR",
"AT+GNSSSTOP",
"AT+WDSS",
"AT+GNSSNMEA",
"AT+WDSI",
"AT+GNSSTTFF",
"AT+WDSW",
"AT+GNSSCONF",
"AT+GNSSLOC",
"AT+SIERRA",
"AT+CLAC",
"AT+KSREP",
"ATI",
"ATI0",
"ATI3",
"ATI8",
"ATI9",
"ATI10",
"AT+GMR",
"AT+CGMR",
"AT+GMM",
"AT+CGMM",
"AT+GMI",
"AT+CGMI",
"AT+KBND",
"AT+KBNDCFG",
"AT+KGSN",
"AT+CMGR",
"AT+SWITRACEMODE",
"AT+CGQREQ",
"AT+CGQMIN",
"AT+CGEQREQ",
"AT+CGEQMIN",
"AT+KCARRIERCFG",
"AT+WMRXPOWER",
"AT+WMTXPOWER",
"AT+RESTOREDEFAULTS",
"AT+KCUS",
"AT+WAMS",
"AT+KALTATZ",
"AT+KALTCFG",
"AT+KNMPSD",
"AT+KDRXCFG",
"AT+KEDRXCFG",
"AT+CCID",
"AT+KOTPW",
"AT+KOTPR",
"AT+WIMEI",
"AT+KSLEEP",
"AT+CPOF",
"AT+CPWROFF",
"AT+CMUX",
"AT+CMEE",
"AT+CTZU",
"AT+CTZR",
"AT+CREG",
"AT+CEREG",
"AT+CGREG",
"AT+CNMI",
"AT+CMGF",
"AT+CSCA",
"AT+CSCS",
"AT+CGEREP",
"AT+HWREV",
"AT+WMSIGTEST",
"AT+KMON",
"AT+NVBU",
"AT+CPAS",
"AT+KSRAT",
"AT+WS46",
"AT+CGAUTH",
"AT+KNWSCANCFG",
"AT+KHWIOCFG",
"AT+WDSD",
"AT+NVSEED",
"AT!SECBOOTCFG",
"AT!OPENLOCK",
"AT!SETLOCK",
"AT!UNLOCK",
"AT!ENTERCND",
"AT!SETCND",
"AT+KCELLMEAS",
"AT+KUSBCOMP",
"AT+KSCAN",
"AT+KCIOTOPT",
"AT+ANTITHEFTPWD",
"AT+ANTITHEFTMODE",
"AT+ANTITHEFTSMSCOUNT",
"AT+ANTITHEFTSMSREAD",
"AT+ANTITHEFTPIN1",
"AT+ANTITHEFTPHNUM",
"AT+ANTITHEFTWAKEWIDTH",
"AT+ANTITHEFTRST",
"AT+DMSUPPORT",
"AT+DMSETCFG",
"AT+DMGETCFG",
"AT+DMSESSION",
"AT+DMWRITE",
"AT+DMREAD",
"AT+DMEVENT",
"AT+DMAPPDATA",
"AT+DMAPPRESP",
"AT+DMAPPCMDIND",
"AT+DMFOTAIND",
"AT+DMFOTACFG",
"AT+DMFWUPGEV",
"AT+DMFWUPGCMD",
"AT!DMCREDWRITE",
"AT!DMCREDCHECK",
"AT+KSWISIMACT",
"AT+KSELACQ",
"AT!PRIID",
"AT+KBOOTCFG",
"\%STATCM",
"+CGEV",
"\%FLTSMS",
"\%LWM2MOPEV",
"\%LWM2MOBJCMDU",
"\%LWM2MEV",
"\%FWUPGEV",
"\%SCANEND",
"\%MEASCMDU",
"AT+GNSSAD",
"AT+KGPIOCFG",
"AT+KGPIO",
"AT+KSYNC",
"AT+KCNXCFG",
"AT+KRIC",
"AT+KCGPADDR",
"AT+WESHDOWN",
"AT+KCNXTIMER",
"AT+KSIMSEL",
"AT+KSIMDET",
"AT+KCNXPROFILE",
"AT+KTEMPMON",
"AT+KCNXUP",
"AT+KADC",
"AT+KCNXDOWN",
"AT+KCELL",
"AT+KPATTERN",
"AT+WPPP",
"AT+KURCCFG",
"AT+KIPOPT",
"ATO1",
"ATO2",
"ATO3",
"ATO4",
"ATO5",
"ATO6",
"ATO7",
"ATO8",
"ATO9",
"ATO10",
"AT+KSSLCRYPTO",
"AT+KSSLCFG",
"AT+KCERTSTORE",
"AT+KCERTDELETE",
"AT+KPRIVKSTORE",
"AT+KPRIVKDELETE",
"AT+KTCPCFG",
"AT+KTCPCNX",
"AT+KTCPCLOSE",
"AT+KTCPDEL",
"AT+KTCPSND",
"AT+KTCPRCV",
"AT+KTCPSTART",
"AT+KTCPSTAT",
"AT+KUDPCFG",
"AT+KUDPCLOSE",
"AT+KUDPDEL",
"AT+KUDPSND",
"AT+KUDPRCV",
"AT+KUDPSTART",
"AT+KHTTPCFG",
"AT+KHTTPDEL",
"AT+KHTTPCNX",
"AT+KHTTPCLOSE",
"AT+KHTTPHEAD",
"AT+KHTTPGET",
"AT+KHTTPHEADER",
"AT+KHTTPPOST",
"AT+KHTTPPUT",
"AT+KHTTPDELETE",
"AT+KFTPCFG",
"AT+KFTPCFGDEL",
"AT+KFTPCNX",
"AT+KFTPDEL",
"AT+KFTPSND",
"AT+KFTPRCV",
"AT+KFTPLS",
"AT+KFTPCLOSE",
NULL};

const char * shortlist[] = {"ATUNDEFINED",
"AT\%TSTEXT",
"AT+CGCMOD",
"ATFW+CGATT",
"ATFW+CGACT",
"ATFW+COPS",
"AT\%CMG",
"AT+CMSS",
"AT\%UPGCMD",
"AT\%FILECMD",
"AT\%FILEDATA",
"RING",
"NO CARRIER"};

void long2char(const uint32_t numin, char *bytesout, size_t len)
{
    static int count0 = 0;
    char c;
    for (int i = 0; i < len; i++)
    {
        c = ((numin >> (i * 8)) & 0xFF);
        if (c == 0) {
            count0++;
            c = 48;
            printf("WARN: 0 found cnt %d\n", count0);
        }

        bytesout[i] = c;
    }
}

uint32_t hash_djb2(unsigned char* str) { // signedness doesn't matter
	uint32_t h = 5381;
	int32_t ch;
 
	while ((ch = *str++) != 0)
		h = ((h << 5) + h) + ch;
 
	return h;
}

#define hashlist fulllist
#define HASHALGO(str) hash_djb2((unsigned char*)str)
/*  collision 
n - m * (1 - ((m-1)/m)^n)
*/
#define MAXDATASIZE 500
struct strdata {
    char *key[MAXDATASIZE];
    size_t str_length[MAXDATASIZE];
    uint32_t hash[MAXDATASIZE];
    char *hashstr[MAXDATASIZE];
};


unsigned int getMax(size_t list[MAXDATASIZE], unsigned int length) {
    unsigned int max = list[0];
    unsigned int idx = 0;
    int i;
    for (i = 0; (i < length) && (list[i] != 0); i++) {
        if (max < list[i]) {
            max = list[i];
            idx = i;
        }
    }
    printf("\tmax %d at idx %d\n",max, i);
    return idx;
}

// int collisions(struct strdata *hashdata, size_t length) {
//     uint32_t (*list)[500] = {0};
//     list = hashdata->hash;
//     unsigned int count = 0;
//     for (int i = 0; i < length && *list[i] != 0; i++) {
//         uint32_t item = *list[i];
//         for (int j = i + 1; j < length && (int)*list[j] != 0; j++) {
//             // printf("\t\t\t\t list j %u", *list[j]);
//             if (item == *list[j]) {
//                 count++;
//                 printf("\tcollision %s-%u %s-%u\n", hashdata->key[i], item, hashdata->key[j], *list[j]);
//             }
//         }
//     }
//     return count;
// }

int collisions(struct strdata *hashdata, size_t length) {
    unsigned int count = 0;
    for (int i = 0; i < length && hashdata->hash[i] != 0; i++) {
        uint32_t item = hashdata->hash[i];
        for (int j = i + 1; j < length && hashdata->hash[j] != 0; j++) {
            // printf("\t\t\t\t list j %u", hashdata->hash[j]);
            if (item == hashdata->hash[j]) {
                count++;
                printf("\tcollision %s-%u %s-%u\n", hashdata->key[i], item, hashdata->key[j], hashdata->hash[j]);
            }
        }
    }
    return count;
}


int collisions_str(struct strdata *hashdata, size_t length) {
    unsigned int count = 0;
    for (int i = 0; i < length && hashdata->hashstr[i] != 0; i++) {
        char *item = (char *)calloc(length + 1, 1);
        strncpy(item, hashdata->hashstr[i], length);
        for (int j = i + 1; j < length && hashdata->hashstr[j] != 0; j++) {
            if (strcmp(item, hashdata->hashstr[j]) == 0) {
                count++;
                printf("\tcollision %s-%s %s-%s\n", hashdata->key[i], item, hashdata->key[j], hashdata->hashstr[j]);
            }
        }
    }
    return count;
}

// #define toupper(__c) \
//   __extension__ ({ __typeof__ (__c) __x = (__c);	\
//       islower (__x) ? (int) __x - 'a' + 'A' : (int) __x;})

static void strtoupper(char *stringin, char *stringout)
{
	size_t size = strlen(stringin);
    for (int i = 0; i < size; ++i)
    {
        stringout[i] = (char)toupper((unsigned char)stringin[i]);
    }
}

/* hash control variable */
#define hashlen 2 // bytes
#define hashmax ((2 << (8*hashlen)) - 1) // numerical



void main(void) {
    struct strdata strdata_list = {0};
    // memcpy(strdata_list, 0, sizeof(struct strdata)*500);

    for (int i = 0; hashlist[i] != NULL; i++)
    {
        strdata_list.key[i] = strdup(hashlist[i]);
        // upper for consistent entries
        char tmp[64] = {0};
        strtoupper(strdata_list.key[i], tmp);
        strtoupper(strdata_list.key[i], strdata_list.key[i]);

        strdata_list.str_length[i] = strlen((const char*)hashlist[i]) + 1;
        strdata_list.hash[i] = hash_djb2((unsigned char*)hashlist[i]) % hashmax;
        printf("%s - %lu - %u\n", hashlist[i], strdata_list.str_length[i], strdata_list.hash[i]);
        
        // convert 2 str
        char *out = (char *) calloc(hashlen + 1, 1);
        long2char(strdata_list.hash[i], out, hashlen);
        printf("%s %d %d\n", out, out[0], out[1]);
        strdata_list.hashstr[i] = out;
    }

    printf("\nFinished\n");
    printf("\n---- STATS ----\n");
    int maxidx = getMax(strdata_list.str_length, MAXDATASIZE);
    printf("MAX LEN %s %lu\n", strdata_list.key[maxidx], strdata_list.str_length[maxidx]);
    printf("Collisions int %d\n", collisions(&strdata_list, MAXDATASIZE));
    printf("Collisions str %d\n", collisions_str(&strdata_list, MAXDATASIZE));
    printf("\n---- STATS END ----\n");

    return;
}