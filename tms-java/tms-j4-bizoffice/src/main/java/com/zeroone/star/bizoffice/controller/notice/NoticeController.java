package com.zeroone.star.bizoffice.controller.notice;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.notice.INoticeService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeUpdateDTO;
import com.zeroone.star.project.j4.bizoffice.notice.NoticeApis;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 通知公告控制器
 * </p>
 * <p>
 * 关键能力：
 * <ul>
 *     <li>POST /notice/add：发布通知/公告；</li>
 *     <li>GET /notice/query：获取通知/公告列表（条件+分页）；</li>
 *     <li>GET /notice/getUpdateVO/{noticeId}：获取通知/公告详情。</li>
 *     <li>PUT /notice/modify-notice：修改通知/公告；</li>
 *     <li>DELETE /notice/delete-notice/{noticeId}：删除通知/公告。</li>
 * </ul>
 * </p>
 * @author akbycnt
 * @author tsubaking
 * @version 1.0.0
 */
// 标识为 REST 控制器，返回值自动序列化为 JSON
@RestController
// 统一路径前缀，方法上只写相对路径
@RequestMapping("/notice")
// OpenAPI 文档分组标签
@Tag(name = "通知公告", description = "通知公告接口")
@RequiredArgsConstructor
public class NoticeController implements NoticeApis {

    private final INoticeService noticeService;

    /**
     * 接口功能：发布通知/公告
     *
     * @param addDTO 新增通知公告数据（标题、分类、文号、作者、来源、推送类型、正文与定时发布信息）
     * @return 发布结果，成功时返回提示信息
     */
    @OperateLog(module = "通知公告", content = "发布通知公告")
    @PostMapping("add")
    @Operation(summary = "发布通知/公告",
            description = "发布一条通知/公告：填写标题、分类、文号、作者、来源、正文与附件；推送类型 1 平台推送、2 司机推送（不传默认 1）；"
                    + "支持按可见范围推送（allVisibleFlag 为 true 时全部可见），支持定时发布（到发布时间后才对外可见）")
    @Override
    public JsonVO<String> addNotice(@Validated @RequestBody NoticeAddDTO addDTO) {
        return noticeService.publishNotice(addDTO);
    }

    /**
     * 接口功能：获取通知/公告列表（条件+分页）
     *
     * @param query 查询条件对象（含分页参数与分类、关键字、时间等筛选字段）
     * @return 分页结果 PageDTO&lt;NoticeVO&gt;，包装在 JsonVO 中
     */
    @GetMapping("query")
    @Operation(summary = "获取通知/公告列表（条件+分页）",
            description = "按关键字（标题/作者/来源）、分类、推送类型、文号、创建人、创建时间区间、发布时间区间分页查询；"
                    + "时间参数格式 yyyy-MM-dd HH:mm:ss")
    @Override
    public JsonVO<PageDTO<NoticeVO>> queryNotice(@Validated NoticeQuery query) {
        return noticeService.queryNoticePage(query);
    }

    /**
     * 接口功能：获取通知/公告详情
     *
     * @param noticeId 通知公告Id，由 Spring 从路径变量绑定
     * @return 详情结果 NoticeDetailVO，包装在 JsonVO 中
     */
    @GetMapping("getUpdateVO/{noticeId}")
    @Operation(summary = "获取通知/公告详情",
            description = "按通知公告ID查询详情，返回标题、分类、推送类型、正文（纯文本与 HTML）、附件地址数组、作者来源及发布时间，用于详情页展示与修改回显")
    @Override
    public JsonVO<NoticeDetailVO> queryNoticeDetail(
            @Parameter(description = "通知公告ID", required = true, example = "1")
            @PathVariable("noticeId") Long noticeId) {
        return noticeService.queryNoticeDetail(noticeId);
    }

    /**
     * 修改通知/公告
     * @param noticeUpdateDTO 通知/公告修改DTO
     * @return JsonVO 修改结果(data为空)
     */
    @OperateLog(module = "通知公告", content = "修改通知公告")
    @PutMapping("/modify-notice")
    @Operation(summary = "修改通知/公告",
            description = "按通知公告ID修改通知/公告内容，字段语义与发布一致；已发布的公告修改后按新的发布时间对外展示")
    @Override
    public JsonVO<?> modifyNotice(@Validated @RequestBody NoticeUpdateDTO noticeUpdateDTO) {
        return noticeService.modifyNotice(noticeUpdateDTO);
    }

    /**
     * 删除通知/公告
     * @param noticeId 通知/公告ID
     * @return JsonVO 删除结果(data为空)
     */
    @OperateLog(module = "通知公告", content = "删除通知公告")
    @DeleteMapping("/delete-notice/{noticeId}")
    @Operation(summary = "删除通知/公告",
            description = "按通知公告ID逻辑删除：记录保留，仅置删除标记。"
                    + "删除后不传 isDeleted 时列表仍会返回该记录，传 isDeleted=0 即可过滤掉已删除的公告；"
                    + "详情接口查不到已删除的记录。")
    @Override
    public JsonVO<?> deleteNotice(@PathVariable("noticeId")
                                  @Parameter(description = "通知公告ID", required = true, example = "1")
                                  Long noticeId) {

        return noticeService.deleteNotice(noticeId);
    }
}
