package com.zeroone.star.project.vo.j5.shipper.mzj;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

/**
 * <p>
 * 描述：联系人信息, 用于编辑页回显
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author muzijiu
 * @version 1.0.0
 */

@Data
@Schema(description = "联系人信息, 用于编辑页回显")
public class ShipperContactVO {

    @Schema(description = "联系人id, 编辑提交时必须回传; 不传会被当成新增")
    private Long contactId;

    @Schema(description = "联系人姓名")
    private String contactName;

    @Schema(description = "联系人电话")
    private String contactPhone;

    @Schema(description = "联系人职位")
    private String position;

    @Schema(description = "备注")
    private String remark;

}
