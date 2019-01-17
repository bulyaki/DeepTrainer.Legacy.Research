//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System.Web.Http;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService.Controllers
{
    [RoutePrefix("api/NeuralNetworkSetup")]
    public class NeuralNetworkSetupController : ApiController
    {
        [Authorize]
        [Route("Parameters")]
        [HttpPost]
        public IHttpActionResult Parameters([FromBody]NeuralNetworkSetupModel setupModel)
        {
            if (setupModel.NeuronCounts.Count < 3 
                || setupModel.ActivationFunctions.Count < 3
                || setupModel.ActivationFunctions.Count != setupModel.NeuronCounts.Count)
            {
                return BadRequest();
            }

            NeuralNetworkManager.Instance.Create(setupModel);

            return Ok();
        }

        [Authorize]
        [Route("Parameters")]
        [HttpGet]
        public IHttpActionResult Parameters()
        {
            if (NeuralNetworkManager.Instance.CurrentModel == null)
            {
                return BadRequest();
            }
            return Ok(NeuralNetworkManager.Instance.CurrentModel);
        }

        protected override void Dispose(bool disposing)
        {
            base.Dispose(disposing);
        }
    }
}
