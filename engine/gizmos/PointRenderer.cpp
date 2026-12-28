#include "PointRenderer.hpp"

#include "LogicalDevice.hpp"
#include "BedrockMath.hpp"
#include "BufferTracker.hpp"

namespace mfa
{

	//-------------------------------------------------------------------------------------------------

	PointRenderer::PointRenderer(std::shared_ptr<mfa::PointPipeline> pointPipeline)
		: _pointPipeline(std::move(pointPipeline))
	{}

	//-------------------------------------------------------------------------------------------------

	void PointRenderer::Draw(
	    RT::CommandRecordState &recordState,
	    glm::vec3 const &position,
	    glm::vec4 const &color,
        float const pointSize
    )
    {
        using namespace mfa;

	     _pointPipeline->BindPipeline(recordState);

        glm::mat4 matrix = Math::Translate(position);

        _pointPipeline->SetPushConstants(
            recordState,
            PointPipeline::PushConstants{.model = glm::transpose(matrix), .color = color, .pointSize = pointSize}
        );

        RB::BindIndexBuffer(recordState, *_indexBuffer, 0, VK_INDEX_TYPE_UINT16);

        RB::BindVertexBuffer(recordState, *_vertexBuffer, 0, 0);

        RB::DrawIndexed(recordState, _indexCount);
    }

    //-------------------------------------------------------------------------------------------------

    void PointRenderer::UpdateBuffers(RT::CommandRecordState & recordState)
	{
	    if (_vertexBuffer != nullptr && _indexBuffer != nullptr) return;

	    std::vector<glm::vec3> vertices{ {0.0f, 0.0f, 0.0f} };
	    std::vector<uint16_t> indices{ 0 };

	    Alias const verticesAlias{ vertices.data(), vertices.size() };
	    Alias const indicesAlias{ indices.data(), indices.size() };

	    auto const vertexStageBuffer = RB::CreateStageBuffer(
            LogicalDevice::GetVkDevice(),
            LogicalDevice::GetPhysicalDevice(),
            verticesAlias.Len(),
            1
        );
	    _vertexBuffer = RB::CreateVertexBuffer(
            LogicalDevice::GetVkDevice(),
            LogicalDevice::GetPhysicalDevice(),
            recordState.commandBuffer,
            *vertexStageBuffer->buffers[0],
            verticesAlias
        );
	    auto const indexStageBuffer = RB::CreateStageBuffer(
            LogicalDevice::GetVkDevice(),
            LogicalDevice::GetPhysicalDevice(),
            indicesAlias.Len(),
            1
        );
	    _indexBuffer = RB::CreateIndexBuffer(
            LogicalDevice::GetVkDevice(),
            LogicalDevice::GetPhysicalDevice(),
            recordState.commandBuffer,
            *indexStageBuffer->buffers[0],
            indicesAlias
        );
	    _indexCount = indices.size();
	    // TODO: Create a new function called addTemporaryMemory that you just pass the memories you want it to preseve
	    std::shared_ptr<int> counter = std::make_shared<int>(LogicalDevice::GetMaxFramePerFlight() + 1);
	    LogicalDevice::AddRenderTask([indexStageBuffer, vertexStageBuffer, counter](RT::CommandRecordState const & recordState)->bool
        {
            (*counter) -= 1;
            if (*counter <= 0)
            {
                return false;
            }
            return true;
        });
	}

    //-------------------------------------------------------------------------------------------------

}