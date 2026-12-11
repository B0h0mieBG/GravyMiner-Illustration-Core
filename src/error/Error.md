# Handle all error in the program. Including but not limited to Json error, network error, protocol errors, general error. Use Enum class for safer handling. This is program error only, 3rd party API error is handle locally.

* Enum NETWORK_ERR (TLS, TCP, all network related error)
Network.  
Range: -60000 to -70000.  

* Enum POOL_ERR (Pool response, error reconnect and any pool related logic issue)  
Pool Range: -5000 to -6000. 


* Enum PROTOCOL_ERR (Protocol error):
This is not to confused with pool, it is error related to job, stratum, all mining protocol that would occur during the program runtime.  
Protocol Range: -3000 to -4000.  

* Enum BACKEND_ERR (backend code): Backend error is report to the terminal like protocol which only show error code.  
Backend Range: -100 to -300.  

* Enum ALGO_ERR: All algorithm issue. report to the terminal, error code only.  
Algo Range: -400 to -500.

* Enum GENERAL_ERR (General Error related to the program): Error that can happen with all component of the program that is not related to listed section.  
General Error: -1 to -50.

* Enum FEE_ERR: Fee related issue. Display as text to let user know.  
Fee Error: -40000 to -50000  

* Enum JSON_ERR: Json related error. Display as code only
Json Error: -32000 to -33000