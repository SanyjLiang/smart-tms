package com.zeroone.star.project.vo.j9.order;

import io.swagger.v3.oas.annotations.media.Schema;
import java.util.List;
import lombok.Data;

/**
 * 订单导入结果。
 *
 * @author j9
 */
@Data
@Schema(description = "订单导入结果")
public class OrderImportResultVO {

    /** 解析到的总行数。 */
    @Schema(description = "解析到的总行数", example = "100")
    private Integer totalCount;

    /** 导入成功行数。 */
    @Schema(description = "导入成功行数", example = "96")
    private Integer successCount;

    /** 导入失败行数。 */
    @Schema(description = "导入失败行数", example = "4")
    private Integer failCount;

    /** 失败明细，仅记录失败行。 */
    @Schema(description = "失败明细，仅记录失败行")
    private List<OrderImportFailVO> failList;
}
