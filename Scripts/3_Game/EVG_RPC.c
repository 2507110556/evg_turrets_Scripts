static const int EVG_ATT_RPC_INT = 20240101;

enum ATT_DataType 
{
    FIRED,
    HIT,
    LOCKED,
    DESTROYED
}

class EVG_ATT_RPC
{
    void OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext ctx)
    {
        private Param1<string> functionName;
        if(!ctx.Read(functionName)) { return; }

        Param3<ParamsReadContext, PlayerIdentity, Object> functionCallData = new Param3<ParamsReadContext, PlayerIdentity, Object>(ctx, sender, target);
        GetGame().GameScript.CallFunctionParams(target, functionName.param1, NULL, functionCallData);
    }

    void SendRPC(string function, Object sendToObject = NULL, Param params = NULL, bool guaranteed = false, PlayerIdentity sendToIdentity = NULL)
    {
        array<ref Param> sendParams = new array<ref Param>();
        sendParams.Insert(new Param1<string>(function));
        sendParams.Insert(params);

        GetGame().RPC(sendToObject, EVG_ATT_RPC_INT, sendParams, guaranteed, sendToIdentity);
    }
}

static ref EVG_ATT_RPC EVG_ATT_RPCManager;
static EVG_ATT_RPC GetEVG_ATT_RPC()
{
	if (!EVG_ATT_RPCManager) { EVG_ATT_RPCManager = new EVG_ATT_RPC(); }

	return EVG_ATT_RPCManager;
}

modded class DayZGame
{
    override void OnRPC(PlayerIdentity sender, Object target, int rpc_type, ParamsReadContext ctx)
	{
        if(rpc_type == EVG_ATT_RPC_INT)
        {
            GetEVG_ATT_RPC().OnRPC(sender, target, rpc_type, ctx);
            return;
        }

        super.OnRPC(sender, target, rpc_type, ctx);
    }
}