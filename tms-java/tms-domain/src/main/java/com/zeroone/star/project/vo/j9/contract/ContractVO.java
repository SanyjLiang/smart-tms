package com.zeroone.star.project.vo.j9.contract;

import com.fasterxml.jackson.annotation.JsonFormat;
import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.time.LocalDate;
import java.time.LocalDateTime;
import java.util.List;

/**
 * 合同列表中的单条合同数据。
 *
 * @author L
 */
@Data
@Schema(description = "合同列表数据")
public class ContractVO {

    @Schema(description = "合同ID，用于编辑、查看操作记录时标识合同", example = "2")
    private Long contractId;

    @Schema(description = "合同编号", example = "01")
    private String contractCode;

    @Schema(description = "合同名称", example = "新合约")
    private String contractName;

    @Schema(description = "签署人类型，业务类别包括货主、车队、司机",example = "1")
    private String signerType;

    @Schema(description = "合同形式编码，表示线上或线下签约", example = "2")
    private Integer signType;

    @Schema(description = "合同类型ID，对应合同类型选项", example = "1")
    private Integer contractType;

    @Schema(description = "合同类型名称，用于列表展示", example = "委托运输协议")
    private String contractTypeName;

    @Schema(description = "合同负责人姓名", example = "智运")
    private String responsibleUserName;

    @Schema(description = "关联订单编号；未关联订单时为空", example = "DD20261116001")
    private String orderNo;

    @Schema(description = "关联运单号；未关联运单时为空", example = "YD20261116001")
    private String waybillNumber;

    @Schema(description = "合同附件列表，包含附件名称、文件类型及访问地址等信息，供前端查看或下载")
    private List<ContractFileVO> contractFile;

    @Schema(description = "合同到期日期，格式为yyyy-MM-dd", type = "string", format = "date", example = "2026-11-17")
    @JsonFormat(pattern = "yyyy-MM-dd")
    private LocalDate expirationDate;

    @Schema(description = "合同状态：0待签署、1已签署、2已作废", example = "1", allowableValues = {"0", "1", "2"})
    private Integer status;

    @Schema(description = "创建人姓名", example = "智运")
    private String createUserName;

    @Schema(description = "合同创建时间，格式为yyyy-MM-dd HH:mm:ss", type = "string", example = "2026-11-16 19:17:31")
    @JsonFormat(pattern = "yyyy-MM-dd HH:mm:ss")
    private LocalDateTime createTime;

    @Schema(description = "合同备注", example = "请及时签署合同")
    private String remark;
    /**
     * 合同附件信息。
     */
    @Data
    @Schema(description = "合同附件信息")
    public static class ContractFileVO {

        @Schema(description = "附件ID", example = "151")
        private Long fileId;

        @Schema(description = "附件所属文件夹类型编码", example = "7")
        private Integer folderType;

        @Schema(description = "附件原始文件名，包含扩展名", example = "2026.iwsds-1.33.pdf")
        private String fileName;

        @Schema(description = "附件大小，单位为字节", example = "1778686")
        private Long fileSize;

        @Schema(description = "附件文件类型", example = "pdf")
        private String fileType;

        @Schema(description = "附件在文件存储中的标识", example = "pr/contract/example.pdf")
        private String fileKey;

        @Schema(description = "附件创建人ID", example = "6")
        private Long creatorId;

        @Schema(description = "附件创建人姓名", example = "智运")
        private String creatorName;

        @Schema(description = "附件访问地址，用于查看或下载附件", example = "http://localhost/file/pr/contract/example.pdf")
        private String fileUrl;
    }
}