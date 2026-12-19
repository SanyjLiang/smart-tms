package com.zeroone.star.bizoffice.service.notice.impl;

import cn.hutool.core.bean.BeanUtil;
import cn.hutool.core.util.StrUtil;
import cn.hutool.http.HtmlUtil;
import com.baomidou.mybatisplus.core.metadata.IPage;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.bizoffice.entity.notice.NoticeDO;
import com.zeroone.star.bizoffice.entity.notice.NoticeVisibleRangeDO;
import com.zeroone.star.bizoffice.mapper.notice.NoticeMapper;
import com.zeroone.star.bizoffice.mapper.notice.NoticeVisibleRangeMapper;
import com.zeroone.star.bizoffice.service.notice.INoticeService;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeUpdateDTO;
import com.zeroone.star.project.dto.j4.bizoffice.notice.NoticeVisibleRangeDTO;
import com.zeroone.star.project.query.j4.bizoffice.notice.NoticeQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeDetailVO;
import com.zeroone.star.project.vo.j4.bizoffice.notice.NoticeVO;
import lombok.RequiredArgsConstructor;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.time.LocalDateTime;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;

/**
 * <p>
 * 描述：通知修改、删除服务接口
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author tsubaking
 * @author akbycnt
 * @version 1.0.0
 */
@Service
@RequiredArgsConstructor
public class NoticeServiceImpl extends ServiceImpl<NoticeMapper, NoticeDO> implements INoticeService {

    /**
     * 当前项目为单企业场景，企业Id 固定为 1；后续接入多租户后改为从登录上下文获取
     */
    private static final Long DEFAULT_ENTERPRISE_ID = 1L;

    /**
     * 推送类型默认值：1 平台推送
     */
    private static final Integer DEFAULT_PUSH_TYPE = 1;

    /**
     * 成功状态码（与通知模块现有接口保持一致）
     */
    private static final Integer SUCCESS_CODE = 200;

    /**
     * 业务参数错误状态码
     */
    private static final Integer PARAMS_INVALID_CODE = 9995;

    private final NoticeMapper noticeMapper;
    private final NoticeVisibleRangeMapper noticeVisibleRangeMapper;

    /**
     * 发布通知/公告
     *
     * @param addDTO 新增通知/公告数据
     * @return 发布结果
     */
    @Override
    @Transactional(rollbackFor = Exception.class)
    public JsonVO<String> publishNotice(NoticeAddDTO addDTO) {
        // 1. 业务校验：部分可见时必须指定可见范围
        if (!Boolean.TRUE.equals(addDTO.getAllVisibleFlag())
                && (addDTO.getVisibleRangeList() == null || addDTO.getVisibleRangeList().isEmpty())) {
            return new JsonVO<>(PARAMS_INVALID_CODE, "部分可见时必须指定可见范围", null);
        }
        // 2. 业务校验：定时发布时发布时间必须晚于当前时间
        if (Boolean.TRUE.equals(addDTO.getScheduledPublishFlag())
                && addDTO.getPublishTime() != null
                && !addDTO.getPublishTime().isAfter(LocalDateTime.now())) {
            return new JsonVO<>(PARAMS_INVALID_CODE, "定时发布时发布时间必须晚于当前时间", null);
        }

        // 3. DTO 转 DO（attachment 入参是地址数组，需拼接成逗号串入库）
        NoticeDO noticeDO = new NoticeDO();
        BeanUtil.copyProperties(addDTO, noticeDO, "attachment");
        noticeDO.setAttachment(joinAttachment(addDTO.getAttachment()));
        noticeDO.setEnterpriseId(DEFAULT_ENTERPRISE_ID);
        if (noticeDO.getNoticePushType() == null) {
            noticeDO.setNoticePushType(DEFAULT_PUSH_TYPE);
        }
        // 4. 未传纯文本内容时，由 HTML 内容提取（需在 copyProperties 之后设置，避免被 null 覆盖）
        if (StrUtil.isBlank(addDTO.getContentText())) {
            noticeDO.setContentText(htmlToText(addDTO.getContentHtml()));
        }
        noticeDO.setDeletedFlag(Boolean.FALSE);
        noticeDO.setCreateUserId(0L);

        // 5. 保存通知主表
        noticeMapper.insert(noticeDO);
        Long noticeId = noticeDO.getNoticeId();

        // 6. 部分可见时保存可见范围（同一事务，复用可见范围 Mapper 批量插入）
        if (!Boolean.TRUE.equals(addDTO.getAllVisibleFlag()) && addDTO.getVisibleRangeList() != null) {
            LocalDateTime now = LocalDateTime.now();
            List<NoticeVisibleRangeDO> visibleRangeDOList = addDTO.getVisibleRangeList().stream()
                    .map(visibleRangeDTO -> {
                        NoticeVisibleRangeDO visibleRangeDO = new NoticeVisibleRangeDO();
                        visibleRangeDO.setNoticeId(noticeId);
                        visibleRangeDO.setDataType(visibleRangeDTO.getDataType());
                        visibleRangeDO.setDataId(visibleRangeDTO.getDataId().intValue());
                        visibleRangeDO.setCreateTime(now);
                        return visibleRangeDO;
                    })
                    .collect(Collectors.toList());
            if (!visibleRangeDOList.isEmpty()) {
                noticeVisibleRangeMapper.insertBatch(visibleRangeDOList);
            }
        }
        return new JsonVO<>(SUCCESS_CODE, "发布成功", "操作成功");
    }

    /**
     * 分页查询通知/公告列表
     *
     * @param query 查询条件
     * @return 分页数据
     */
    @Override
    @SuppressWarnings("unchecked")
    public JsonVO<PageDTO<NoticeVO>> queryNoticePage(NoticeQuery query) {
        Page<NoticeVO> page = new Page<>(query.getPageIndex(), query.getPageSize());
        IPage<NoticeVO> result = noticeMapper.selectNoticePage(page, query);
        return new JsonVO<>(SUCCESS_CODE, "操作成功", PageDTO.create((Page<NoticeVO>) result));
    }

    /**
     * 查询通知/公告详情
     *
     * @param noticeId 通知/公告ID
     * @return 详情数据，不存在或已删除时 data 为 null
     */
    @Override
    public JsonVO<NoticeDetailVO> queryNoticeDetail(Long noticeId) {
        // 逻辑删除由 @TableLogic 自动过滤，已删除的公告查不到
        NoticeDO noticeDO = noticeMapper.selectById(noticeId);
        if (noticeDO == null) {
            return new JsonVO<>(PARAMS_INVALID_CODE, "通知公告不存在或已删除", null);
        }

        // DO -> VO，模型转换集中在此；attachment 在 DO 中是逗号分隔的字符串，需单独转换为地址数组
        NoticeDetailVO detailVO = new NoticeDetailVO();
        BeanUtil.copyProperties(noticeDO, detailVO, "attachment");
        detailVO.setNoticeTypeName(noticeMapper.selectNoticeTypeName(noticeDO.getNoticeTypeId()));
        detailVO.setPublishFlag(noticeDO.getPublishTime() != null
                && !noticeDO.getPublishTime().isAfter(LocalDateTime.now()));
        detailVO.setAttachment(splitAttachment(noticeDO.getAttachment()));

        // 仅部分可见时才查询可见范围，全部可见直接跳过
        if (Boolean.FALSE.equals(noticeDO.getAllVisibleFlag())) {
            List<NoticeVisibleRangeDTO> visibleRangeList = noticeMapper.selectVisibleRangeList(noticeId);
            detailVO.setVisibleRangeList(visibleRangeList == null ? Collections.emptyList() : visibleRangeList);
        }
        return new JsonVO<>(SUCCESS_CODE, "操作成功", detailVO);
    }

    /**
     * 删除通知/公告
     *
     * @param noticeId 通知/公告ID
     * @return JsonVO
     */
    @Override
    public JsonVO<?> deleteNotice(Long noticeId) {
        noticeMapper.logicDelete(noticeId.toString());
        return new JsonVO(200, "删除成功", null);
    }

    /**
     * 修改通知/公告
     *
     * @param noticeUpdateDTO 通知/公告修改DTO
     * @return JsonVO
     */
    @Transactional(rollbackFor = Exception.class)
    @Override
    public JsonVO<?> modifyNotice(NoticeUpdateDTO noticeUpdateDTO) {
        // 1. DTO 转 DO（attachment 入参是地址数组，需拼接成逗号串入库）
        NoticeDO noticeDO = new NoticeDO();
        BeanUtil.copyProperties(noticeUpdateDTO, noticeDO, "attachment");
        noticeDO.setAttachment(joinAttachment(noticeUpdateDTO.getAttachment()));

        // 2. 未传纯文本内容时，由 HTML 内容提取（需在 copyProperties 之后设置，避免被 null 覆盖）
        if (StrUtil.isBlank(noticeUpdateDTO.getContentText())) {
            noticeDO.setContentText(htmlToText(noticeUpdateDTO.getContentHtml()));
        }

        // 3. 更新通知主表
        noticeMapper.updateById(noticeDO);

        // 4. 同步可见范围：先删旧、后插新（全部可见时仅清除旧记录）
        Long noticeId = noticeUpdateDTO.getNoticeId();
        noticeVisibleRangeMapper.deleteByNoticeId(noticeId);
        if (!noticeUpdateDTO.getAllVisibleFlag()) {
            List<NoticeVisibleRangeDTO> visibleRangeList = noticeUpdateDTO.getVisibleRangeList();
            if (visibleRangeList != null && !visibleRangeList.isEmpty()) {
                LocalDateTime now = LocalDateTime.now();
                // 4.1. 转换可见范围列表为 DO 列表
                List<NoticeVisibleRangeDO> visibleRangeDOList = visibleRangeList.stream()
                        .map(visibleRangeDTO -> {
                            NoticeVisibleRangeDO visibleRangeDO = new NoticeVisibleRangeDO();
                            visibleRangeDO.setNoticeId(noticeId);
                            visibleRangeDO.setDataType(visibleRangeDTO.getDataType());
                            visibleRangeDO.setDataId(visibleRangeDTO.getDataId().intValue());
                            visibleRangeDO.setCreateTime(now);
                            return visibleRangeDO;
                        })
                        .toList();
                // 4.2. 批量插入可见范围列表
                noticeVisibleRangeMapper.insertBatch(visibleRangeDOList);
            }
        }

        return new JsonVO(200, "修改成功", null);
    }

    /**
     * 将附件地址数组拼接为入库用的逗号分隔字符串
     * <p>传 null 表示未提供附件、保持原值不变；传空数组表示清空附件（落库为空串，
     * 否则 updateById 会忽略 null 字段导致清不掉）</p>
     *
     * @param attachment 附件地址（key）数组
     * @return 逗号分隔的附件串，未提供附件时返回null，无附件时返回空串
     */
    private String joinAttachment(List<String> attachment) {
        if (attachment == null) {
            return null;
        }
        return attachment.stream()
                .filter(StrUtil::isNotBlank)
                .map(String::trim)
                .collect(Collectors.joining(","));
    }

    /**
     * 将入库的逗号分隔附件串拆成地址数组
     *
     * @param attachment 附件地址（key），多个以英文逗号分隔
     * @return 附件地址数组，无附件时返回空列表
     */
    private List<String> splitAttachment(String attachment) {
        if (StrUtil.isBlank(attachment)) {
            return Collections.emptyList();
        }
        return Arrays.stream(attachment.split(","))
                .map(String::trim)
                .filter(StrUtil::isNotBlank)
                .collect(Collectors.toList());
    }

    /**
     * 将 HTML 内容转换为纯文本
     *
     * @param html HTML 内容
     * @return 纯文本内容（HTML 为空时返回空字符串）
     */
    private String htmlToText(String html) {
        if (StrUtil.isBlank(html)) {
            return "";
        }
        // 1. 常见换行/块级标签先替换为换行符，尽量保留段落结构
        String text = html
                .replaceAll("(?i)<br\\s*/?>", "\n")
                .replaceAll("(?i)</(p|div|li|h[1-6]|tr)>", "\n");
        // 2. 去除其余所有 HTML 标签
        text = HtmlUtil.cleanHtmlTag(text);
        // 3. 反转义 HTML 实体（如 &nbsp; &amp; &lt; 等）
        text = HtmlUtil.unescape(text);
        // 4. 压缩连续空白、去除首尾空白
        return text.replaceAll("[ \\t\\x0B\\f\\r]+", " ").trim();
    }
}
