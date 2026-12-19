package com.zeroone.star.notify.service.impl;

import com.baomidou.mybatisplus.core.conditions.query.LambdaQueryWrapper;
import com.baomidou.mybatisplus.core.conditions.update.LambdaUpdateWrapper;
import com.baomidou.mybatisplus.extension.plugins.pagination.Page;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.notify.entity.Notice;
import com.zeroone.star.notify.entity.NoticeViewRecord;
import com.zeroone.star.notify.entity.NoticeVisibleRange;
import com.zeroone.star.notify.mapper.NoticeMapper;
import com.zeroone.star.notify.mapper.NoticeViewRecordMapper;
import com.zeroone.star.notify.mapper.NoticeVisibleRangeMapper;
import com.zeroone.star.project.query.j7.notify.NoticeQuery;
import com.zeroone.star.project.query.j7.notify.NoticeViewRecordQuery;
import com.zeroone.star.notify.service.NoticeService;
import com.zeroone.star.project.vo.j7.notify.NoticeDetailVO;
import com.zeroone.star.project.vo.j7.notify.NoticeViewRecordVO;
import com.zeroone.star.project.vo.j7.notify.NoticeVO;
import com.zeroone.star.project.vo.j7.notify.NoticeVisibleRangeVO;
import jakarta.annotation.Resource;
import jakarta.servlet.http.HttpServletRequest;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.util.StringUtils;
import org.springframework.web.context.request.RequestContextHolder;
import org.springframework.web.context.request.ServletRequestAttributes;

import java.time.LocalDateTime;
import java.util.List;

/**
 * <p>
 * 描述：通知公告服务实现
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Drums小白
 * @version 1.0.0
 */
@Service
public class NoticeServiceImpl implements NoticeService {

    @Resource
    private NoticeMapper noticeMapper;

    @Resource
    private NoticeViewRecordMapper noticeViewRecordMapper;

    @Resource
    private NoticeVisibleRangeMapper noticeVisibleRangeMapper;

    @Resource
    private UserHolder userHolder;

    @Override
    public PageDTO<NoticeVO> queryNoticeList(NoticeQuery query) {
        long pageIndex = query.getPageIndex() <= 0 ? 1 : query.getPageIndex();
        long pageSize = query.getPageSize() <= 0 ? 10 : query.getPageSize();

        LambdaQueryWrapper<Notice> wrapper = new LambdaQueryWrapper<>();
        wrapper.eq(Notice::getDeletedFlag, Boolean.FALSE);
        if (query.getNoticeTypeId() != null) {
            wrapper.eq(Notice::getNoticeTypeId, query.getNoticeTypeId());
        }
        if (query.getNoticePushType() != null) {
            wrapper.eq(Notice::getNoticePushType, query.getNoticePushType());
        }
        if (query.getEnterpriseId() != null) {
            wrapper.eq(Notice::getEnterpriseId, query.getEnterpriseId());
        }
        if (StringUtils.hasText(query.getTitle())) {
            wrapper.like(Notice::getTitle, query.getTitle().strip());
        }
        if (query.getPublishTimeStart() != null) {
            wrapper.ge(Notice::getPublishTime, query.getPublishTimeStart());
        }
        if (query.getPublishTimeEnd() != null) {
            wrapper.le(Notice::getPublishTime, query.getPublishTimeEnd());
        }
        wrapper.orderByDesc(Notice::getPublishTime).orderByDesc(Notice::getNoticeId);

        Page<Notice> page = noticeMapper.selectPage(new Page<>(pageIndex, pageSize), wrapper);
        List<NoticeVO> rows = page.getRecords().stream().map(NoticeServiceImpl::toVO).toList();
        Page<NoticeVO> voPage = new Page<>(pageIndex, pageSize, page.getTotal());
        voPage.setRecords(rows);
        return PageDTO.create(voPage);
    }

    @Override
    public NoticeDetailVO getNoticeDetail(Long noticeId) {
        Notice notice = noticeMapper.selectById(noticeId);
        if (notice == null || Boolean.TRUE.equals(notice.getDeletedFlag())) {
            throw new IllegalArgumentException("通知公告不存在");
        }
        return toDetailVO(notice);
    }

    @Override
    public PageDTO<NoticeViewRecordVO> queryViewRecordList(NoticeViewRecordQuery query) {
        long pageIndex = query.getPageIndex() <= 0 ? 1 : query.getPageIndex();
        long pageSize = query.getPageSize() <= 0 ? 10 : query.getPageSize();

        LambdaQueryWrapper<NoticeViewRecord> wrapper = new LambdaQueryWrapper<>();
        if (query.getNoticeId() != null) {
            wrapper.eq(NoticeViewRecord::getNoticeId, query.getNoticeId());
        }
        if (query.getEmployeeId() != null) {
            wrapper.eq(NoticeViewRecord::getEmployeeId, query.getEmployeeId());
        }
        if (query.getCreateTimeStart() != null) {
            wrapper.ge(NoticeViewRecord::getCreateTime, query.getCreateTimeStart());
        }
        if (query.getCreateTimeEnd() != null) {
            wrapper.le(NoticeViewRecord::getCreateTime, query.getCreateTimeEnd());
        }
        wrapper.orderByDesc(NoticeViewRecord::getUpdateTime).orderByDesc(NoticeViewRecord::getNoticeId);

        Page<NoticeViewRecord> page = noticeViewRecordMapper.selectPage(new Page<>(pageIndex, pageSize), wrapper);
        List<NoticeViewRecordVO> rows = page.getRecords().stream().map(NoticeServiceImpl::toRecordVO).toList();
        Page<NoticeViewRecordVO> voPage = new Page<>(pageIndex, pageSize, page.getTotal());
        voPage.setRecords(rows);
        return PageDTO.create(voPage);
    }

    @Override
    @Transactional(rollbackFor = Exception.class)
    public NoticeDetailVO readNotice(Long noticeId) {
        Notice notice = noticeMapper.selectById(noticeId);
        if (notice == null || Boolean.TRUE.equals(notice.getDeletedFlag())) {
            throw new IllegalArgumentException("通知公告不存在");
        }

        Long employeeId = currentUserId();
        String[] clientInfo = clientInfo();
        boolean firstView = false;
        if (employeeId != null) {
            // 更新阅读记录：存在则累计阅读次数并更新最后访问信息，不存在则新增
            NoticeViewRecord record = noticeViewRecordMapper.selectOne(new LambdaQueryWrapper<NoticeViewRecord>()
                    .eq(NoticeViewRecord::getNoticeId, noticeId)
                    .eq(NoticeViewRecord::getEmployeeId, employeeId));
            LocalDateTime now = LocalDateTime.now();
            if (record == null) {
                firstView = true;
                record = new NoticeViewRecord();
                record.setNoticeId(noticeId);
                record.setEmployeeId(employeeId);
                record.setPageViewCount(1);
                record.setFirstIp(clientInfo[0]);
                record.setFirstUserAgent(clientInfo[1]);
                record.setLastIp(clientInfo[0]);
                record.setLastUserAgent(clientInfo[1]);
                record.setCreateTime(now);
                record.setUpdateTime(now);
                noticeViewRecordMapper.insert(record);
            } else {
                record.setPageViewCount(record.getPageViewCount() == null ? 1 : record.getPageViewCount() + 1);
                record.setLastIp(clientInfo[0]);
                record.setLastUserAgent(clientInfo[1]);
                record.setUpdateTime(now);
                noticeViewRecordMapper.update(record, new LambdaUpdateWrapper<NoticeViewRecord>()
                        .eq(NoticeViewRecord::getNoticeId, noticeId)
                        .eq(NoticeViewRecord::getEmployeeId, employeeId));
            }
        }

        // 更新公告的 PV/UV：PV 每次访问加一，UV 仅首次访问加一
        LambdaUpdateWrapper<Notice> update = new LambdaUpdateWrapper<Notice>()
                .eq(Notice::getNoticeId, noticeId)
                .setSql("page_view_count = IFNULL(page_view_count, 0) + 1");
        if (firstView) {
            update.setSql("user_view_count = IFNULL(user_view_count, 0) + 1");
        }
        noticeMapper.update(null, update);
        return toDetailVO(noticeMapper.selectById(noticeId));
    }

    private NoticeDetailVO toDetailVO(Notice notice) {
        NoticeDetailVO vo = new NoticeDetailVO();
        vo.setNoticeId(notice.getNoticeId());
        vo.setNoticeTypeId(notice.getNoticeTypeId());
        vo.setNoticePushType(notice.getNoticePushType());
        vo.setEnterpriseId(notice.getEnterpriseId());
        vo.setTitle(notice.getTitle());
        vo.setAllVisibleFlag(notice.getAllVisibleFlag());
        vo.setScheduledPublishFlag(notice.getScheduledPublishFlag());
        vo.setPublishTime(notice.getPublishTime());
        vo.setContentText(notice.getContentText());
        vo.setContentHtml(notice.getContentHtml());
        vo.setAttachment(notice.getAttachment());
        vo.setPageViewCount(notice.getPageViewCount());
        vo.setUserViewCount(notice.getUserViewCount());
        vo.setSource(notice.getSource());
        vo.setAuthor(notice.getAuthor());
        vo.setDocumentNumber(notice.getDocumentNumber());
        vo.setCreateUserId(notice.getCreateUserId());
        vo.setUpdateTime(notice.getUpdateTime());
        vo.setCreateTime(notice.getCreateTime());
        // 组装可见范围
        List<NoticeVisibleRange> ranges = noticeVisibleRangeMapper.selectList(
                new LambdaQueryWrapper<NoticeVisibleRange>().eq(NoticeVisibleRange::getNoticeId, notice.getNoticeId()));
        vo.setVisibleRanges(ranges.stream().map(r -> {
            NoticeVisibleRangeVO rv = new NoticeVisibleRangeVO();
            rv.setDataType(r.getDataType());
            rv.setDataId(r.getDataId());
            rv.setCreateTime(r.getCreateTime());
            return rv;
        }).toList());
        return vo;
    }

    private static NoticeVO toVO(Notice notice) {
        NoticeVO vo = new NoticeVO();
        vo.setNoticeId(notice.getNoticeId());
        vo.setNoticeTypeId(notice.getNoticeTypeId());
        vo.setNoticePushType(notice.getNoticePushType());
        vo.setTitle(notice.getTitle());
        vo.setScheduledPublishFlag(notice.getScheduledPublishFlag());
        vo.setPublishTime(notice.getPublishTime());
        vo.setSource(notice.getSource());
        vo.setAuthor(notice.getAuthor());
        vo.setPageViewCount(notice.getPageViewCount());
        vo.setUserViewCount(notice.getUserViewCount());
        vo.setCreateTime(notice.getCreateTime());
        return vo;
    }

    private static NoticeViewRecordVO toRecordVO(NoticeViewRecord record) {
        NoticeViewRecordVO vo = new NoticeViewRecordVO();
        vo.setNoticeId(record.getNoticeId());
        vo.setEmployeeId(record.getEmployeeId());
        vo.setPageViewCount(record.getPageViewCount());
        vo.setFirstIp(record.getFirstIp());
        vo.setFirstUserAgent(record.getFirstUserAgent());
        vo.setLastIp(record.getLastIp());
        vo.setLastUserAgent(record.getLastUserAgent());
        vo.setCreateTime(record.getCreateTime());
        vo.setUpdateTime(record.getUpdateTime());
        return vo;
    }

    /**
     * 获取当前登录用户id，未登录返回 null
     */
    private Long currentUserId() {
        try {
            UserDTO user = userHolder.getCurrentUser();
            if (user == null || user.getId() == null) {
                return null;
            }
            return Long.parseLong(user.getId());
        } catch (Exception e) {
            return null;
        }
    }

    /**
     * 获取当前请求的 IP 与 User-Agent
     */
    private static String[] clientInfo() {
        try {
            ServletRequestAttributes attrs =
                    (ServletRequestAttributes) RequestContextHolder.getRequestAttributes();
            if (attrs != null) {
                HttpServletRequest request = attrs.getRequest();
                String ip = request.getHeader("X-Forwarded-For");
                if (ip == null || ip.isBlank()) {
                    ip = request.getRemoteAddr();
                }
                return new String[]{ip, request.getHeader("User-Agent")};
            }
        } catch (Exception ignored) {
            // 无请求上下文时使用空值
        }
        return new String[]{"", ""};
    }
}
