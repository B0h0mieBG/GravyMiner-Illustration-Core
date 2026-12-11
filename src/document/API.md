# This Document contain API Mapping and Design for Project Gravy.
## Update on 12/07/2026, API now only include Public interface that can be called. 
## All Privated and protected API is no longer included. Specific algorithm subclass aren't included

Note: API files seperate into different section and sub-section and indicated by different header size below. 
Sub-sections are section contain API.  

Tools API aren't list in this document, tools is discribe in it own header and source file.

----
# ALGORITHM
### Guarantee that the right algorithm is selected. Return INVALID if not found.
---
purse(const char) = return ID for API.  
name(ID) = return name str.  
alName(ID) = return alternative str.

enum Id (uint32) = invalid, meraki. Byte layout: family | epoch/1000 | variant | coin.
enum Family (uint32) = unknown, progpow.
family(Id) = return the Family of an Id (top byte).
isValid(Id) = true if Id is not invalid.
isProgPow(Id) = true if Id belongs to the ProgPow family.
parse(const std::string&) = string overload of parse(const char*).

# PROTOCOL  
### Provide template for all jobs including result and create JSON template for the pool usage.
## JOB
---
### Build job template
- public  
setPoolHeight(uint64)  
setPoolTarget(const Buffer&)  
setCleanJob(bool)  
setJobID(const std::string&)  
getHeight() const  
getTarget() const = pool target.  
getJobID() const  
clone() = copy job into shared_ptr<Job>. Subclass handle.  
algo() = return Algorithm::Id of the subclass, read only. Subclass handle.  

## Result (Job result and Submit Template)
---
JobResult (struct): jobId, nonce, difficulty, deviceIndex, algo. Filled by worker.  
ProgPowJobResult (struct, JobResult): headerHash, mixHash.  
SubmitResult (struct): constructor(seq, jobId, diff, actualDiff, id, deviceIndex, algo) starts the clock. done() = set elapsed ms. Members: seq, Id, jobId, diff, actualDif, deviceIndex, elapsed, algo.  
ShareStatus (struct): rejected, accepted, stale. total() = sum of all three.  

## Client (Base)
---
### Handle Connection for stratum protocal. Have IClient

- Public:  

constructor and destructor  
enum SocketState: Machine state.  
state(): return statemachine.  

- Protected: Subclass handle these function. Communication between subclass and Client. 

int connect(url): parse and call connect from network with real ip.   
disconnect(): request diconnect, do nothing if already done.   
send(const char*, size_t): send data.  

onConnected(): subclass handle what to do after connected to network.  
onConnecting(): handle what to do while connecting and before connected.   
onClosing(): handle connection drop accidentally.  
onDisconnected(): handle shutting down. call when network report back net disconnected
onDisconnecting(): this is call when disconnect() from master is called.
onError(int err): handle all error.  
onData(const char*, size_t): when data arrive from network.  

- Private (belong to client):

onDNS(): handle DNS lookup. DNS search perform solely by client.  
onTimer(const Timer*): action upon internal timer trigger.  
kRetryMs: retry timer.  

- Private (Communication from network -> Client VIA ICLIENT)

netConnected(): connected status.  
netDisconnected(): disconnected status.  
netClosing(): network is closing. Accidental closing, reason send via netError.
netError(int): receive error reason from network as int.
netData(const char* data, size_t): net data sent and receive communication

## Stratum Client (Control Protocol Communication)
### Subclass of Client. Decide everything that has to do with server communication. It hold common function that use by algo specific and forward to it subclass.
- public

constructor  
destructor  

- protected: (subclass handle this, algo specific parameter)

* Sending Communication.

submitShare(const JobResult&): submit found share. call this internally after Wsubmit queue the jobresult.
sendAuthorize(): send authorize request.
sendSubscribe(): send subcribe request.


* Receiving Communication.

onShareSubmission(): helper function  for what to do after submit share. this is to handle whatever happen between submitShare and it job is to see whether the share is rejected, accepted, stale and call the correct function. 
onStaleShare(): what to do when return result are stale.  
onRejectedShare(): what to do when result is rejected.  
onAcceptedShare(): what to do when result accepted.  
onSetTarget(const rapidjson::Value&): what to do when server sent target.  
onNotify(const rapidjson::Value&): handle notification.  
onAuthorize(const rapidjson::Value&): handle authorize respond.  
onSubscribe(const rapidjson::value&): handle subsribe respond.  

buildJob(const rapidjson& value, <share ptr> job*): call job subclass to build job


- private: 

subcribe id = 1, auth id = 2, ping id = 2,000,000,000  
enum SessionState: {NotLogin, Subscribe, Authorized}. Pool State from return json message. 
struct ShareStatus (rejected, accepted, total): int;
Handle all IStratum function.
OnLogin():  what to do after login, login() call this.
all User Credential.

ping(): send ping with it id.
onPing(const rapidjson::value&): repond to ping with the recorded id.

- public (interface IStratum): Communication to Stratum from Worker and Frontend. Only the nescessary class need to include stratum file to create a stratum.
Stratum push out job to worker, worker never ask for job from stratum.

int login(url, workerN, wallet, passwd): log creditential. Call Onlogin after done. Only verify url, user mistake on worker, wallet and passwd can be safely ignore anyway.  
createStratum(Algo::Id, loop): create correct Stratum subclass.
int getTotalShare();
getAcceptedShare();
getStaleShare();
getRejectedShare();
Wsubmit(JobResult&) = Worker submit the found result to stratum to send over network, queue as async and wake the loop.  
setBackend(IBackend*) = set Backend (base class of worker).

// For JobTemplate, it will be push from Stratum to worker after it is done building, using IBackend (Base class of worker).

# NETWORK
### Provide network connectivity. Send receive via TCP, TLS, SOCK5 and other socket. Member of client only. All state MUST let client know to update state machine. Have Interface: INETWORK

## URL
---
### Provide Template for Internet URL, IP, and parse function.
- Public 

isTls() const: tls flag.
isValid() const: valid flag.  
parse(const char*): parse char to URL.  
isEqual(const Url&): check if it is the same.  

- Getter & Setter

char* getURL() const
setURL(const char*)
uint16 Port(uint16) const
bool Tls() cost

- Private

copy (const Url&)
move (Url&)

## TCP
---
### communicate via TCP using LibUV.
- Public

int connect(const url&): connect to the internet.  
disconnect(): INTENTIONALLY close connection.  
send(const char*, size_t): send message.

- Private: These function doesn't interact with Client, it is use to communicate with libuv

onConnected(uv_connect_t*, int): connected, start reading.  
onRead(uv_stream_t*, ssize_t, const uv_buf_t*): data arrive.  
onWrite(uv_write_t*, int): handle sent data
onClosed(uv_handle_t*, int): connection dropped, non intentional. this call when connect is closed and after onError, reason already sent with onError.
onDisconnected(uv_handle_t*, int): close the connection intentional.   
onError(int uvErr): process uv error and call netError and close the handle, hand to onClosed.  
AllocBuffer(uv_handle_t*, size_t, uv_buf_t*): allowlicate buffer for reading.  

# JSON
### provide json template for all json communication with pool. Json, JsonReader and Json Request file. Have minimal api.
---

# Error Class
### Handle all error in the program. Including but not limited to Json error, network error, protocol errors, general error.
### use the header file for the definition. Static class

# Controller Class
### Top class ownership, start everything. Has IController for subclass to talk to.