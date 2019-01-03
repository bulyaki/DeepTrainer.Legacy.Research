//***************************************************************************
//	copyright            : (C) 2018 by Peter Bulyaki
//***************************************************************************

using System.Net;
using System.Net.Http;
using System.Web.Http;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService.Controllers
{
    public class NeuralNetworkSetupController : ApiController
    {
        [HttpPost]
        public IHttpActionResult SetParameters([FromBody]NeuralNetworkSetupModel setupModel)
        {
            if (setupModel.NeuronCounts.Count < 3 
                || setupModel.ActivationFunctions.Count < 3
                || setupModel.ActivationFunctions.Count != setupModel.NeuronCounts.Count)
            {
                return ResponseMessage(Request.CreateResponse(HttpStatusCode.BadRequest));
            }

            NeuralNetworkManager.Instance.Create(setupModel);

            return Ok();
        }

        [HttpGet]
        public NeuralNetworkSetupModel GetParameters()
        {
            return NeuralNetworkManager.Instance.CurrentModel;
        }

        protected override void Dispose(bool disposing)
        {
            base.Dispose(disposing);
        }
    }

}
