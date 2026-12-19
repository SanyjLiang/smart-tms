package com.zeroone.star.project.vo.j5.shipper.ggk;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

@Data
public class AssignTrasactionVO {
    @Schema(description = "业务负责人名称")
    String name;
}
