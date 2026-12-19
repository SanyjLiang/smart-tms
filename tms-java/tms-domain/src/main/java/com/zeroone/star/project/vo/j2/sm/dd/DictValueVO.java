package com.zeroone.star.project.vo.j2.sm.dd;

import cn.hutool.core.date.DateTime;
import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;
import org.springframework.format.annotation.DateTimeFormat;

import java.util.Date;


@Schema(description = "字典值VO")
@Data
public class DictValueVO {

    @Schema(description = "字典名称id", example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictValueId;

    @Schema(description = "字典类型id",example = "1", requiredMode = Schema.RequiredMode.REQUIRED)
    private Long dictKeyId;

    @Schema(description = "编码", example = "Q10", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueCode;

    @Schema(description = "字典名称", example = "重型牵引车", requiredMode = Schema.RequiredMode.REQUIRED)
    private String valueName;

    @Schema(description = "备注", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
    private String remark;

    @Schema(description = "排序", defaultValue = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer sort;

    @Schema(description = "删除标志", defaultValue = "0", requiredMode = Schema.RequiredMode.REQUIRED)
    private Integer deletedFlag;
//
//    @Schema(description = "创建时间",defaultValue = "2023-07-04 12:08:23", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
//    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
//    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
//    private Date createTime;
//
//    @Schema(description = "更新时间",example = "2023-07-04 12:08:23", requiredMode = Schema.RequiredMode.NOT_REQUIRED)
//    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss", timezone = "GMT+8")
//    @DateTimeFormat(pattern = "yyyy-MM-dd HH:mm:ss")
//    private Date updateTime;
}
