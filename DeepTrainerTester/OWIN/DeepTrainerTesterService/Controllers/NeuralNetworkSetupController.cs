//***************************************************************************
//	copyright            : (C) 2019 by Peter Bulyaki
//***************************************************************************

using System.Web.Http;
using DeepTrainerTesterService.Models;

namespace DeepTrainerTesterService.Controllers
{
    [Authorize]
    [RoutePrefix("api/NeuralNetworkSetup")]
    public class NeuralNetworkSetupController : ApiController
    {
        [Route("Parameters")]
        [HttpPost]
        public IHttpActionResult Parameters([FromBody]NeuralNetworkSetupModel setupModel)
        {
            if (!ModelState.IsValid) return BadRequest(ModelState);
            try { NeuralNetworkManager.ForUser(User).Create(setupModel); }
            catch (System.ArgumentException ex) { return BadRequest(ex.Message); }
            catch (System.FormatException ex) { return BadRequest(ex.Message); }
            return Ok();
        }

        [Route("Parameters")]
        [HttpGet]
        public IHttpActionResult Parameters()
        {
            var model = NeuralNetworkManager.ForUser(User).CurrentModel;
            if (model == null) return BadRequest("Set up a network first.");
            return Ok(model);
        }
    }
}
