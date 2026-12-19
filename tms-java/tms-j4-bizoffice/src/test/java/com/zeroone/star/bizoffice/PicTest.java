package com.zeroone.star.bizoffice;

import cn.hutool.json.JSONUtil;
import com.zeroone.star.bizoffice.entity.pic.PicDO;
import com.zeroone.star.bizoffice.service.pic.IPicService;
import com.zeroone.star.bizoffice.service.pic.impl.MsPicMapper;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicAddDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicDTO;
import com.zeroone.star.project.dto.j4.bizoffice.pic.PicEnableDTO;
import com.zeroone.star.project.query.j4.bizoffice.pic.PicPageQuery;
import com.zeroone.star.project.vo.j4.bizoffice.pic.PicVO;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.http.HttpStatus;
import org.springframework.transaction.annotation.Transactional;
import org.springframework.web.server.ResponseStatusException;

import java.time.LocalDateTime;
import java.util.Map;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.junit.jupiter.api.Assertions.assertFalse;
import static org.junit.jupiter.api.Assertions.assertNotNull;
import static org.junit.jupiter.api.Assertions.assertNull;
import static org.junit.jupiter.api.Assertions.assertThrows;
import static org.junit.jupiter.api.Assertions.assertTrue;

/**
 * <p>
 * 描述：APP轮播图片服务测试（分页、新增、修改、启停用及转换组件）
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class PicTest extends AbstractBizofficeTest {

    @Resource
    IPicService picService;

    @Resource
    MsPicMapper msPicMapper;

    @Test
    void testServiceCapability() {
        // IPicService 继承 IService<PicDO> 后应具备通用能力
        long count = picService.count();
        PicDO none = picService.getById(-1L);
        System.out.println("t_pic 记录数 = " + count + "，getById(-1) = " + none);

        assertTrue(count >= 0);
        assertNull(none);
    }

    @Test
    void testMsPicMapper() {
        PicAddDTO addDTO = new PicAddDTO();
        addDTO.setType(1);
        addDTO.setTitle("转换测试");
        addDTO.setImgKey("img/c.png");
        addDTO.setRemark("备注");

        PicDO pic = msPicMapper.picAddDtoToPicDO(addDTO);
        assertNotNull(pic);
        assertEquals("转换测试", pic.getTitle());
        assertEquals("img/c.png", pic.getImgKey());

        pic.setEnableFlag((byte) 1);
        PicVO vo = msPicMapper.picDOToPicVO(pic);
        System.out.println("转换后的VO = " + JSONUtil.toJsonStr(vo));
        assertTrue(vo.getEnableFlag(), "enableFlag=1 应转成 true");

        assertNull(msPicMapper.picAddDtoToPicDO(null));
        assertNull(msPicMapper.picDOToPicVO(null));
    }

    @Test
    @Transactional
    void testQueryPicPage() {
        insertEmployee(BASE_ID + 40, "pic_user");
        loginAs("pic_user");
        insertPic(BASE_ID + 41, ENTERPRISE_ID, 1, "轮播A", 2);
        insertPic(BASE_ID + 42, ENTERPRISE_ID, 1, "轮播B", 1);
        insertPic(BASE_ID + 43, ENTERPRISE_ID + 100, 1, "他人企业的轮播", 0);

        PicPageQuery query = new PicPageQuery();
        query.setType(1);
        PageDTO<PicVO> page = picService.queryPicPage(query);
        System.out.println(JSONUtil.toJsonPrettyStr(page));

        assertEquals(2, page.getTotal(), "只应查到本企业的轮播");
        assertEquals("轮播B", page.getRows().get(0).getTitle(), "排序号小的应排在前面");
    }

    @Test
    @Transactional
    void testAddPic() {
        insertEmployee(BASE_ID + 44, "pic_add");
        loginAs("pic_add");

        PicAddDTO dto = new PicAddDTO();
        dto.setType(2);
        dto.setTitle("新增轮播");
        dto.setImgKey("img/a.png");

        Long picId = picService.addPic(dto);
        assertNotNull(picId, "新增应返回主键");

        Map<String, Object> row = jdbc.queryForMap(
                "SELECT enterprise_id, enable_flag, seq, start_time, end_time FROM t_pic WHERE pic_id = ?", picId);
        System.out.println("新增结果 = " + row);
        assertEquals(ENTERPRISE_ID, ((Number) row.get("enterprise_id")).longValue());
        assertEquals(1, ((Number) row.get("enable_flag")).intValue(), "新建默认启用");
        assertEquals(0, ((Number) row.get("seq")).intValue(), "排序号默认 0");
        assertNotNull(row.get("start_time"));
        assertNotNull(row.get("end_time"));
    }

    @Test
    @Transactional
    void testModifyPic() {
        insertEmployee(BASE_ID + 45, "pic_modify");
        loginAs("pic_modify");
        insertPic(BASE_ID + 46, ENTERPRISE_ID, 1, "改前标题", 0);

        PicDTO dto = new PicDTO();
        dto.setPicId(BASE_ID + 46);
        dto.setType(1);
        dto.setTitle("改后标题");
        dto.setImgKey("img/b.png");
        dto.setRemark("新备注");
        assertTrue(picService.modifyPic(dto));

        Map<String, Object> row = jdbc.queryForMap(
                "SELECT title, remark, img_key FROM t_pic WHERE pic_id = ?", BASE_ID + 46);
        System.out.println("修改结果 = " + row);
        assertEquals("改后标题", row.get("title"));
        assertEquals("新备注", row.get("remark"));

        PicDTO missing = new PicDTO();
        missing.setPicId(BASE_ID + 47);
        missing.setType(1);
        missing.setTitle("不存在");
        missing.setImgKey("img/x.png");
        assertFalse(picService.modifyPic(missing), "记录不存在应返回 false");

        insertPic(BASE_ID + 48, ENTERPRISE_ID + 100, 1, "别家企业的轮播", 0);
        PicDTO other = new PicDTO();
        other.setPicId(BASE_ID + 48);
        other.setType(1);
        other.setTitle("越权修改");
        other.setImgKey("img/y.png");
        ResponseStatusException forbidden = assertThrows(ResponseStatusException.class,
                () -> picService.modifyPic(other));
        System.out.println("跨企业修改异常 = " + forbidden.getStatusCode());
        assertEquals(HttpStatus.FORBIDDEN, forbidden.getStatusCode());

        PicDTO badRange = new PicDTO();
        badRange.setPicId(BASE_ID + 46);
        badRange.setType(1);
        badRange.setTitle("时间非法");
        badRange.setImgKey("img/z.png");
        badRange.setStartTime(LocalDateTime.now().plusDays(2));
        badRange.setEndTime(LocalDateTime.now());
        ResponseStatusException badRequest = assertThrows(ResponseStatusException.class,
                () -> picService.modifyPic(badRange));
        System.out.println("时间区间异常 = " + badRequest.getStatusCode());
        assertEquals(HttpStatus.BAD_REQUEST, badRequest.getStatusCode());
    }

    @Test
    @Transactional
    void testUpdateEnable() {
        insertEmployee(BASE_ID + 49, "pic_enable");
        loginAs("pic_enable");
        insertPic(BASE_ID + 50, ENTERPRISE_ID, 1, "开关测试", 0);

        PicEnableDTO dto = new PicEnableDTO();
        dto.setPicId(BASE_ID + 50);
        dto.setEnableFlag(false);
        assertTrue(picService.updateEnable(dto));

        Integer flag = jdbc.queryForObject(
                "SELECT enable_flag FROM t_pic WHERE pic_id = ?", Integer.class, BASE_ID + 50);
        System.out.println("禁用后的 enable_flag = " + flag);
        assertEquals(0, flag.intValue());
    }

    private void insertPic(long picId, long enterpriseId, int type, String title, int seq) {
        jdbc.update("""
                INSERT INTO t_pic (pic_id, type, enterprise_id, title, img_key, seq,
                                   start_time, end_time, create_user_id, create_user_name)
                VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
                """, picId, type, enterpriseId, title, "img/test.png", seq,
                LocalDateTime.now().minusDays(1), LocalDateTime.now().plusDays(30), BASE_ID, "测试用户");
    }
}
