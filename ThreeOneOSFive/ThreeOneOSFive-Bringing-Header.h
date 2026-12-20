//
//  ThreeOneOSFive-Bridging-Header.h
//  Expose C / ObjC exploit + helpers to Swift.
//

// Existing project
#import "exploit/bad_query.h"
#import "exploit/mcm_bridge.h"
#import "exploit/wallpaper_zip.h"
#import "kexploit/kexploit_opa334.h"
#import "kexploit/sandbox_escape.h"
#import "kexploit/kutils.h"
#import "kexploit/krw.h"
#import "helpers/AppIconHelper.h"
#import "helpers/DisplayIdentity.h"

// Feature merge — sandbox backends from Exploit zip
#import "exploit/worse_query.h"
#import "exploit/pathleak.h"
#import "exploit/Hotd0gShim.h"