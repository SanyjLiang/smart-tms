package com.zeroone.star.project.dto;

import io.swagger.v3.oas.annotations.media.Schema;
import lombok.Data;

import java.util.List;

/**
 * <p>
 * 描述：附件文件对象
 * </p>
 * <p>用于两处：</p>
 * <ol>
 *   <li>通用上传接口 {@code POST /support/file/upload} 的返回体；</li>
 *   <li>各业务入参的附件字段（如核销凭证、费用凭证、提交核算附件、核算凭证），统一为 FileDTO 数组。</li>
 * </ol>
 * <p>落库约定：业务表的 attachment 列为 varchar，服务端统一取数组中<b>第一个</b>文件的 url 入库，
 * 通过 {@link #firstUrl(List)} 获取；不保存整个数组，避免改动表结构。</p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author saber
 * @version 1.0.0
 */
@Data
@Schema(description = "附件文件对象")
public class FileDTO {

    /**
     * FastDFS 文件路径，形如 group1/M00/00/00/xxx.pdf，可直接拼到文件服务域名后访问
     */
    @Schema(description = "文件访问地址（FastDFS 路径，如 group1/M00/00/00/xxx.pdf）",
            example = "group1/M00/00/00/demo.jpg")
    private String url;

    /**
     * 上传时的原始文件名，仅用于展示，不影响存储路径
     */
    @Schema(description = "原始文件名", example = "对账单.pdf")
    private String name;

    /**
     * 文件字节数，用于前端展示大小
     */
    @Schema(description = "文件大小（字节）", example = "102400")
    private Long size;

    /**
     * 取附件数组中第一个文件的 url，用于写入业务表的 varchar 附件列。
     * <p>前端未传、传空数组、或首元素 url 为空时返回 null，由调用方决定是否允许为空。</p>
     *
     * @param files 附件数组，可为 null
     * @return 首个文件的 url；无有效文件时返回 null
     */
    public static String firstUrl(List<FileDTO> files) {
        if (files == null || files.isEmpty()) {
            return null;
        }
        FileDTO first = files.get(0);
        if (first == null || first.getUrl() == null || first.getUrl().isBlank()) {
            return null;
        }
        return first.getUrl();
    }
}
