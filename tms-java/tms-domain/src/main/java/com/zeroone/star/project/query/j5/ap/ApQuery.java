package com.zeroone.star.project.query.j5.ap;
import com.zeroone.star.project.vo.j5.ap.AccountApplyVO;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
@Data
@Schema(description = "查询query")
public class ApQuery extends AccountApplyVO {
    @Schema(description = "货主名称", example = "易运科技有限公司", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String shipperName;
    @Schema(description = "司机",  requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long driverId;
    @Schema(description = "车辆", example = "豫C8763S", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private Long vehicleId;
    @Schema(description = "车队")
    private Long fleetId;
    @Schema(description = "运单号", example = "SO202611200001", requiredMode = Schema.RequiredMode.REQUIRED)
    private String waybillNumber;
}
