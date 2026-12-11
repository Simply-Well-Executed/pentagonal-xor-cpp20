// SPDX-License-Identifier: 0BSD
#include "../shared/PLATINIUM_TREE_HASH.hpp"
namespace {
using namespace GLONASS::PLATINIUM::TREE_HASH;
constexpr char empty[]="4b825dc642cb6eb9a060e54bf8d69288fbee4904";
constexpr char root[]="4da49b00b46fe4b75d40628f9336cc663a3e5a5a";
constexpr char subtree[]="fcc4e5590ebba5250dee11be32f79e3d0935a362";
// Frozen Z subtree, intentionally unsorted input.
constexpr ENTRY entries[]{
 {"44984216520/toolong_arithmetic_test.vcxproj",MODE::FILE,TYPE::BLOB,"7fcbf5472385c99324881facc8bdb4a3528d4b03"},
 {"44984216520",MODE::DIRECTORY,TYPE::TREE,subtree},
 {"44984216520/JSTAR-results.json",MODE::FILE,TYPE::BLOB,"ad2c2f1a35bb659ab59014c2e8fe0537e615d752"},
 {"44984216520/JSTAR-evidence.zip.sha256",MODE::FILE,TYPE::BLOB,"4113cc0b694fce36ca27f09c411c552c4017748d"},
 {"44984216520/JSTAR-evidence.zip",MODE::FILE,TYPE::BLOB,"696bd82e0706bc17d7efb9fcad2da5a1f55bb305"}
};
constexpr bool cases() noexcept {
 U64 work[5]{};Digest d{};
 if(!verify_tree_ids({empty,nullptr,0},work))return false;
 if(!verify_tree_ids({root,entries,5},work))return false;
 if(!hash_directory({root,entries,5},"44984216520",d,work)||!FRESH_GitBlob::matches(d,subtree,40))return false;
 if(verify_tree_ids({empty,entries,5},work))return false;
 U64 small[1]{};if(verify_tree_ids({root,entries,5},small))return false;
 ENTRY altered[]{entries[0],entries[1],entries[2],entries[3],entries[4]};
 altered[0].mode=MODE::EXEC;if(verify_tree_ids({root,altered,5},work))return false;
 altered[0]=entries[0];altered[1].oid=empty;if(verify_tree_ids({root,altered,5},work))return false;
 altered[1]=entries[1];altered[4]=entries[3];if(verify_tree_ids({root,altered,5},work))return false;
 constexpr ENTRY dir{"foo",MODE::DIRECTORY,TYPE::TREE,empty},file{"foo.bar",MODE::FILE,TYPE::BLOB,empty},later{"foo0",MODE::FILE,TYPE::BLOB,empty};
 if(!before(file,dir)||!before(dir,later)||before(dir,file))return false;
 return eq(mode_text(MODE::DIRECTORY),"40000")&&eq(mode_text(MODE::LINK),"120000")&&eq(mode_text(MODE::SUBMODULE),"160000");
}
static_assert(cases());
}
int main(){return cases()?0:1;}
